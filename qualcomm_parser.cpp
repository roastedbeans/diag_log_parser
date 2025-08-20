#include "qualcomm_parser.h"
#include "lte_log_parser.h"
#include "fileio.h"
#include <cstring>
#include <iostream>
#include <sstream>
#include <iomanip>

QualcommParser::QualcommParser() :
    io_device(nullptr),
    check_crc(true),
    display_format("x"),
    gsmtapv3(false)
{
    // Initialize LTE parser
    lte_parser = std::make_unique<DiagLteLogParser>();
    
    // Register LTE log processing functions
    register_lte_processors();
}

QualcommParser::~QualcommParser() = default;

void QualcommParser::register_lte_processors() {
    using namespace diagcmd;
    
    // Register only essential LTE log processors for testing
    auto lte_id = [](auto code) { return diag_log_get_lte_item_id(static_cast<uint16_t>(code)); };
    
    process[lte_id(diag_log_code_lte::LOG_LTE_ML1_SERVING_CELL_MEAS_AND_EVAL)] = 
        [this](const QcDiagLogHeader& h, const std::vector<uint8_t>& b) {
            return lte_parser->parse_lte_ml1_scell_meas(h, b);
        };
    
    process[lte_id(diag_log_code_lte::LOG_LTE_ML1_NEIGHBOR_MEASUREMENTS)] = 
        [this](const QcDiagLogHeader& h, const std::vector<uint8_t>& b) {
            return lte_parser->parse_lte_ml1_ncell_meas(h, b);
        };
    
    process[lte_id(diag_log_code_lte::LOG_LTE_RRC_OTA_MESSAGE)] = 
        [this](const QcDiagLogHeader& h, const std::vector<uint8_t>& b) {
            return lte_parser->parse_lte_rrc(h, b);
        };
    
    process[lte_id(diag_log_code_lte::LOG_LTE_RRC_SERVING_CELL_INFO)] = 
        [this](const QcDiagLogHeader& h, const std::vector<uint8_t>& b) {
            return lte_parser->parse_lte_rrc_cell_info(h, b);
        };
}

void QualcommParser::set_io_device(FileIO* device) {
    io_device = device;
}

std::unique_ptr<ParseResult> QualcommParser::parse_diag(
    const std::vector<uint8_t>& pkt, 
    bool hdlc_encoded, 
    bool has_crc) {
    
    if (pkt.size() < 3) {
        return nullptr;
    }

    std::vector<uint8_t> data = pkt;
    
    if (hdlc_encoded) {
        data = util::unwrap(pkt);
    }

    // Check and strip CRC if present
    if (has_crc) {
        if (check_crc && data.size() >= 2) {
            uint16_t calculated_crc = util::dm_crc16(std::vector<uint8_t>(data.begin(), data.end() - 2));
            uint16_t packet_crc = (data[data.size() - 1] << 8) | data[data.size() - 2];
            if (calculated_crc != packet_crc) {
                std::cout << "CRC mismatch: expected 0x" << std::hex << calculated_crc 
                         << ", got 0x" << packet_crc << std::dec << std::endl;
            }
        }
        if (data.size() >= 2) {
            data.resize(data.size() - 2);
        }
    }

    if (data.empty()) {
        return nullptr;
    }

    uint8_t cmd_code = data[0];
    
    switch (cmd_code) {
        case diagcmd::DIAG_VERNO_F:
            return parse_diag_version(data);
        case diagcmd::DIAG_LOG_F:
            return parse_diag_log(data);
        case diagcmd::DIAG_LOG_CONFIG_F:
            return parse_diag_log_config(data);
        case diagcmd::DIAG_EXT_BUILD_ID_F:
            return parse_diag_ext_build_id(data);
        default:
            std::cout << "Unknown DIAG command: 0x" << std::hex << (int)cmd_code << std::dec << std::endl;
            break;
    }
    
    return nullptr;
}

std::unique_ptr<ParseResult> QualcommParser::parse_diag_log(const std::vector<uint8_t>& pkt) {
    if (pkt.size() < 16) {
        std::cout << "Log packet too short: " << pkt.size() << " bytes" << std::endl;
        return nullptr;
    }

    QcDiagLogHeader header;
    std::memcpy(&header, pkt.data(), sizeof(header));
    
    std::vector<uint8_t> body(pkt.begin() + 16, pkt.end());
    
    if (body.size() != (header.length2 - 12)) {
        std::cout << "Length mismatch: expected " << (header.length2 - 12) 
                 << ", got " << body.size() << std::endl;
    }

    std::cout << "Processing log ID: 0x" << std::hex << header.log_id << std::dec << std::endl;

    auto it = process.find(header.log_id);
    if (it != process.end()) {
        return it->second(header, body);
    } else {
        std::cout << "No processor for log ID: 0x" << std::hex << header.log_id << std::dec << std::endl;
    }
    
    return nullptr;
}

std::unique_ptr<ParseResult> QualcommParser::parse_diag_version(const std::vector<uint8_t>& pkt) {
    if (pkt.size() < 47) {
        return nullptr;
    }

    auto result = std::make_unique<ParseResult>();
    
    std::string compile_date(pkt.begin() + 1, pkt.begin() + 12);
    std::string compile_time(pkt.begin() + 12, pkt.begin() + 20);
    std::string release_date(pkt.begin() + 20, pkt.begin() + 31);
    std::string release_time(pkt.begin() + 31, pkt.begin() + 39);
    std::string chipset(pkt.begin() + 39, pkt.begin() + 47);
    
    result->stdout_msg = "Compile: " + compile_date + "/" + compile_time +
                        ", Release: " + release_date + "/" + release_time +
                        ", Chipset: " + chipset;
    
    return result;
}

std::unique_ptr<ParseResult> QualcommParser::parse_diag_log_config(const std::vector<uint8_t>& pkt) {
    if (pkt.size() < 8) {
        return nullptr;
    }
    
    auto result = std::make_unique<ParseResult>();
    
    uint32_t pkt_id, cmd_id;
    std::memcpy(&pkt_id, &pkt[0], 4);
    std::memcpy(&cmd_id, &pkt[4], 4);
    
    result->stdout_msg = "Log Config - Packet ID: 0x" + 
                        std::to_string(pkt_id) + ", Command ID: 0x" + 
                        std::to_string(cmd_id);
    
    return result;
}

std::unique_ptr<ParseResult> QualcommParser::parse_diag_ext_build_id(const std::vector<uint8_t>& pkt) {
    if (pkt.size() < 12) {
        return nullptr;
    }
    
    auto result = std::make_unique<ParseResult>();
    std::string build_id(pkt.begin() + 12, pkt.end());
    result->stdout_msg = "Build ID: " + build_id;
    return result;
}

void QualcommParser::run_diag() {
    if (!io_device) {
        std::cout << "No IO device set" << std::endl;
        return;
    }
    
    std::vector<uint8_t> old_buf;
    
    while (true) {
        auto buf = io_device->read(0x1000, true); // HDLC decode
        
        if (buf.empty()) {
            std::cout << "No more data to read" << std::endl;
            break;
        }
        
        std::cout << "Read " << buf.size() << " bytes" << std::endl;
        
        // Combine with previous buffer
        std::vector<uint8_t> combined;
        combined.insert(combined.end(), old_buf.begin(), old_buf.end());
        combined.insert(combined.end(), buf.begin(), buf.end());
        
        // Split on frame delimiter (0x7e)
        std::vector<std::vector<uint8_t>> packets;
        std::vector<uint8_t> current_packet;
        
        for (size_t i = 0; i < combined.size(); i++) {
            if (combined[i] == 0x7e) {
                if (!current_packet.empty()) {
                    packets.push_back(current_packet);
                    current_packet.clear();
                }
            } else {
                current_packet.push_back(combined[i]);
            }
        }
        
        // Keep incomplete packet for next iteration
        if (combined.empty() || combined.back() != 0x7e) {
            old_buf = current_packet;
        } else {
            old_buf.clear();
        }
        
        std::cout << "Found " << packets.size() << " packets" << std::endl;
        
        // Process each complete packet
        for (size_t i = 0; i < packets.size(); i++) {
            const auto& packet = packets[i];
            if (packet.empty()) continue;
            
            std::cout << "\n--- Packet " << (i+1) << " (" << packet.size() << " bytes) ---" << std::endl;
            
            auto result = parse_diag(packet);
            if (result) {
                if (!result->stdout_msg.empty()) {
                    std::cout << "Result: " << result->stdout_msg << std::endl;
                }
                if (!result->cp_packets.empty()) {
                    std::cout << "Generated " << result->cp_packets.size() << " GSMTAP packets" << std::endl;
                }
            } else {
                std::cout << "No result from parsing" << std::endl;
            }
        }
    }
}

void QualcommParser::test_lte_parsing(const std::vector<uint8_t>& raw_data) {
    std::cout << "\n=== Testing LTE Parser with " << raw_data.size() << " bytes ===" << std::endl;
    
    // Print hex dump of first 64 bytes
    std::cout << "First 64 bytes (hex): ";
    for (size_t i = 0; i < std::min(raw_data.size(), size_t(64)); i++) {
        if (i % 16 == 0) std::cout << "\n";
        std::cout << std::setfill('0') << std::setw(2) << std::hex << (int)raw_data[i] << " ";
    }
    std::cout << std::dec << std::endl;
    
    auto result = parse_diag(raw_data);
    if (result) {
        std::cout << "\nParsing successful!" << std::endl;
        if (!result->stdout_msg.empty()) {
            std::cout << "Message: " << result->stdout_msg << std::endl;
        }
        if (!result->layer.empty()) {
            std::cout << "Layer: " << result->layer << std::endl;
        }
        std::cout << "CP packets: " << result->cp_packets.size() << std::endl;
        std::cout << "UP packets: " << result->up_packets.size() << std::endl;
    } else {
        std::cout << "\nParsing failed or no result" << std::endl;
    }
}