#include "util.h"
#include <cstring>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <cmath>

namespace util {

const uint16_t crc_table[256] = {
    0x0000, 0x1189, 0x2312, 0x329b, 0x4624, 0x57ad, 0x6536, 0x74bf,
    0x8c48, 0x9dc1, 0xaf5a, 0xbed3, 0xca6c, 0xdbe5, 0xe97e, 0xf8f7,
    0x1081, 0x0108, 0x3393, 0x221a, 0x56a5, 0x472c, 0x75b7, 0x643e,
    0x9cc9, 0x8d40, 0xbfdb, 0xae52, 0xdaed, 0xcb64, 0xf9ff, 0xe876,
    0x2102, 0x308b, 0x0210, 0x1399, 0x6726, 0x76af, 0x4434, 0x55bd,
    0xad4a, 0xbcc3, 0x8e58, 0x9fd1, 0xeb6e, 0xfae7, 0xc87c, 0xd9f5,
    0x3183, 0x200a, 0x1291, 0x0318, 0x77a7, 0x662e, 0x54b5, 0x453c,
    0xbdcb, 0xac42, 0x9ed9, 0x8f50, 0xfbef, 0xea66, 0xd8fd, 0xc974,
    0x4204, 0x538d, 0x6116, 0x709f, 0x0420, 0x15a9, 0x2732, 0x36bb,
    0xce4c, 0xdfc5, 0xed5e, 0xfcd7, 0x8868, 0x99e1, 0xab7a, 0xbaf3,
    0x5285, 0x430c, 0x7197, 0x601e, 0x14a1, 0x0528, 0x37b3, 0x263a,
    0xdecd, 0xcf44, 0xfddf, 0xec56, 0x98e9, 0x8960, 0xbbfb, 0xaa72,
    0x6306, 0x728f, 0x4014, 0x519d, 0x2522, 0x34ab, 0x0630, 0x17b9,
    0xef4e, 0xfec7, 0xcc5c, 0xddd5, 0xa96a, 0xb8e3, 0x8a78, 0x9bf1,
    0x7387, 0x620e, 0x5095, 0x411c, 0x35a3, 0x242a, 0x16b1, 0x0738,
    0xffcf, 0xee46, 0xdcdd, 0xcd54, 0xb9eb, 0xa862, 0x9af9, 0x8b70,
    0x8408, 0x9581, 0xa71a, 0xb693, 0xc22c, 0xd3a5, 0xe13e, 0xf0b7,
    0x0840, 0x19c9, 0x2b52, 0x3adb, 0x4e64, 0x5fed, 0x6d76, 0x7cff,
    0x9489, 0x8500, 0xb79b, 0xa612, 0xd2ad, 0xc324, 0xf1bf, 0xe036,
    0x18c1, 0x0948, 0x3bd3, 0x2a5a, 0x5ee5, 0x4f6c, 0x7df7, 0x6c7e,
    0xa50a, 0xb483, 0x8618, 0x9791, 0xe32e, 0xf2a7, 0xc03c, 0xd1b5,
    0x2942, 0x38cb, 0x0a50, 0x1bd9, 0x6f66, 0x7eef, 0x4c74, 0x5dfd,
    0xb58b, 0xa402, 0x9699, 0x8710, 0xf3af, 0xe226, 0xd0bd, 0xc134,
    0x39c3, 0x284a, 0x1ad1, 0x0b58, 0x7fe7, 0x6e6e, 0x5cf5, 0x4d7c,
    0xc60c, 0xd785, 0xe51e, 0xf497, 0x8028, 0x91a1, 0xa33a, 0xb2b3,
    0x4a44, 0x5bcd, 0x6956, 0x78df, 0x0c60, 0x1de9, 0x2f72, 0x3efb,
    0xd68d, 0xc704, 0xf59f, 0xe416, 0x90a9, 0x8120, 0xb3bb, 0xa232,
    0x5ac5, 0x4b4c, 0x79d7, 0x685e, 0x1ce1, 0x0d68, 0x3ff3, 0x2e7a,
    0xe70e, 0xf687, 0xc41c, 0xd595, 0xa12a, 0xb0a3, 0x8238, 0x93b1,
    0x6b46, 0x7acf, 0x4854, 0x59dd, 0x2d62, 0x3ceb, 0x0e70, 0x1ff9,
    0xf78f, 0xe606, 0xd49d, 0xc514, 0xb1ab, 0xa022, 0x92b9, 0x8330,
    0x7bc7, 0x6a4e, 0x58d5, 0x495c, 0x3de3, 0x2c6a, 0x1ef1, 0x0f78
};

const std::string XXD_SET = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!\"#$%&'()*+,-./:;<=>?@[\\]^_`{|}~";

uint16_t dm_crc16(const std::vector<uint8_t>& data) {
    uint16_t ret = 0xffff;
    for (uint8_t b : data) {
        ret = (ret >> 8) ^ crc_table[(ret ^ b) & 0xff];
    }
    return ret ^ 0xffff;
}

std::vector<uint8_t> wrap(const std::vector<uint8_t>& data) {
    std::vector<uint8_t> result;
    for (uint8_t byte : data) {
        if (byte == 0x7d) {
            result.push_back(0x7d);
            result.push_back(0x5d);
        } else if (byte == 0x7e) {
            result.push_back(0x7d);
            result.push_back(0x5e);
        } else {
            result.push_back(byte);
        }
    }
    return result;
}

std::vector<uint8_t> unwrap(const std::vector<uint8_t>& data) {
    std::vector<uint8_t> result;
    for (size_t i = 0; i < data.size(); i++) {
        if (data[i] == 0x7d && i + 1 < data.size()) {
            if (data[i + 1] == 0x5e) {
                result.push_back(0x7e);
                i++; // Skip next byte
            } else if (data[i + 1] == 0x5d) {
                result.push_back(0x7d);
                i++; // Skip next byte
            } else {
                result.push_back(data[i]);
            }
        } else {
            result.push_back(data[i]);
        }
    }
    return result;
}

std::vector<uint8_t> generate_packet(const std::vector<uint8_t>& data) {
    std::vector<uint8_t> packet = data;
    uint16_t crc = dm_crc16(data);
    
    // Add CRC in little-endian
    packet.push_back(crc & 0xff);
    packet.push_back((crc >> 8) & 0xff);
    
    // Wrap the packet
    packet = wrap(packet);
    
    // Add frame delimiter
    packet.push_back(0x7e);
    
    return packet;
}

std::chrono::system_clock::time_point parse_qxdm_ts(uint64_t ts) {
    uint64_t ts_upper = ts >> 16;
    uint16_t ts_lower = ts & 0xffff;
    
    // Epoch: 1980-01-06 00:00:00 UTC
    std::tm epoch_tm = {};
    epoch_tm.tm_year = 80;  // 1980
    epoch_tm.tm_mon = 0;    // January
    epoch_tm.tm_mday = 6;
    epoch_tm.tm_hour = 0;
    epoch_tm.tm_min = 0;
    epoch_tm.tm_sec = 0;
    
    std::time_t epoch_time = std::mktime(&epoch_tm);
    auto epoch = std::chrono::system_clock::from_time_t(epoch_time);
    
    // Calculate microseconds: ts_upper * 1.25 + ts_lower * (1/40960)
    auto microseconds = std::chrono::microseconds(
        static_cast<int64_t>(ts_upper * 1250 + ts_lower * 1000000 / 40960)
    );
    
    return epoch + microseconds;
}

std::chrono::system_clock::time_point parse_sdm_ts(uint32_t ts_upper_32bits, uint16_t ts_lower_16bits) {
    uint64_t ts_upper = static_cast<uint64_t>(ts_upper_32bits) << 16;
    uint64_t ts_ms = ts_upper + ts_lower_16bits;
    double ts_s = ts_ms / 1000.0;
    
    if (ts_s == 0) {
        return std::chrono::system_clock::now();
    }
    
    auto duration = std::chrono::duration_cast<std::chrono::system_clock::duration>(
        std::chrono::duration<double>(ts_s)
    );
    return std::chrono::system_clock::time_point(duration);
}

std::string xxd(const std::vector<uint8_t>& buf, bool stdout_flag) {
    std::stringstream ss;
    
    for (size_t i = 0; i < buf.size(); i += 16) {
        // Hex part
        for (size_t j = 0; j < 16; j++) {
            if (i + j < buf.size()) {
                ss << std::setfill('0') << std::setw(2) << std::hex << static_cast<int>(buf[i + j]);
            } else {
                ss << "  ";
            }
            if (j < 15) ss << " ";
        }
        
        ss << "\t";
        
        // ASCII part
        for (size_t j = 0; j < 16 && i + j < buf.size(); j++) {
            char c = static_cast<char>(buf[i + j]);
            if (XXD_SET.find(c) != std::string::npos) {
                ss << c;
            } else {
                ss << ".";
            }
        }
        
        ss << "\n";
    }
    ss << "-------- end --------";
    
    std::string result = "Hexdump: \n" + ss.str();
    if (stdout_flag) {
        printf("%s\n", result.c_str());
        return "";
    }
    return result;
}

std::string xxd_oneline(const std::vector<uint8_t>& buf, bool stdout_flag) {
    std::stringstream ss;
    for (size_t i = 0; i < buf.size(); i++) {
        ss << std::setfill('0') << std::setw(2) << std::hex << static_cast<int>(buf[i]);
        if (i < buf.size() - 1) ss << " ";
    }
    ss << "\n-------- end --------";
    
    std::string result = "Hexdump: \n" + ss.str();
    if (stdout_flag) {
        printf("%s\n", result.c_str());
        return "";
    }
    return result;
}

uint32_t calculate_ul_earfcn(uint32_t dl_earfcn) {
    uint32_t offset = 0;
    
    if (dl_earfcn < 9660) {        // B1-B28
        offset = 18000;
    } else if (dl_earfcn > 9769 && dl_earfcn < 9920) {    // B30-31
        offset = 17890;
    } else if (dl_earfcn > 65535 && dl_earfcn < 67136) {  // B65-66
        offset = 65536;
    } else if (dl_earfcn > 67535 && dl_earfcn < 67836) {  // B68
        offset = 65136;
    } else if (dl_earfcn > 68335 && dl_earfcn < 68486) {  // B70
        offset = 64636;
    } else if (dl_earfcn > 68585 && dl_earfcn < 69466) {  // B71-74
        offset = 64536;
    } else if (dl_earfcn > 70365 && dl_earfcn < 70596) {  // B85-87
        offset = 63636;
    } else if (dl_earfcn > 70595 && dl_earfcn < 70646) {  // B88
        offset = 63635;
    }
    
    return dl_earfcn + offset;
}

std::string convert_mcc(uint8_t mcc_digit_2, uint8_t mcc_digit_1, uint8_t mcc_digit_0) {
    if (mcc_digit_2 > 0x09 || mcc_digit_1 > 0x09 || mcc_digit_0 > 0x09) {
        throw std::invalid_argument("Invalid digit in MCC");
    }
    
    std::stringstream ss;
    ss << std::setfill('0') << std::setw(3) << (mcc_digit_2 * 100 + mcc_digit_1 * 10 + mcc_digit_0);
    return ss.str();
}

std::string convert_mnc(uint8_t mnc_digit_2, uint8_t mnc_digit_1, uint8_t mnc_digit_0) {
    if (mnc_digit_2 > 0x09 || mnc_digit_1 > 0x09 || (mnc_digit_0 > 0x09 && mnc_digit_0 < 0xf)) {
        throw std::invalid_argument("Invalid digit in MNC");
    }
    
    std::stringstream ss;
    if (mnc_digit_0 == 0xf) {
        ss << std::setfill('0') << std::setw(2) << (mnc_digit_2 * 10 + mnc_digit_1);
    } else {
        ss << std::setfill('0') << std::setw(3) << (mnc_digit_2 * 100 + mnc_digit_1 * 10 + mnc_digit_0);
    }
    return ss.str();
}

std::pair<std::string, std::string> unpack_mcc_mnc(const std::vector<uint8_t>& mcc_mnc_bin) {
    if (mcc_mnc_bin.size() < 3) {
        return {"000", "00"};
    }
    
    // Reverse byte order and extract digits
    uint32_t mcc_mnc_val = (mcc_mnc_bin[2] << 16) | (mcc_mnc_bin[1] << 8) | mcc_mnc_bin[0];
    
    uint8_t mcc_digit_2 = mcc_mnc_val & 0xf;
    uint8_t mcc_digit_1 = (mcc_mnc_val >> 4) & 0xf;
    uint8_t mcc_digit_0 = (mcc_mnc_val >> 8) & 0xf;
    
    uint8_t mnc_digit_0 = (mcc_mnc_val >> 12) & 0xf;
    uint8_t mnc_digit_2 = (mcc_mnc_val >> 16) & 0xf;
    uint8_t mnc_digit_1 = (mcc_mnc_val >> 20) & 0xf;
    
    try {
        std::string mcc = convert_mcc(mcc_digit_2, mcc_digit_1, mcc_digit_0);
        std::string mnc = convert_mnc(mnc_digit_2, mnc_digit_1, mnc_digit_0);
        return {mcc, mnc};
    } catch (const std::exception&) {
        return {"N/A", "N/A"};
    }
}

std::tuple<std::string, std::string, uint16_t> unpack_lai(const std::vector<uint8_t>& lai_bin) {
    if (lai_bin.size() < 5) {
        return {"000", "00", 0};
    }
    
    std::vector<uint8_t> mcc_mnc_part(lai_bin.begin(), lai_bin.begin() + 3);
    auto mcc_mnc = unpack_mcc_mnc(mcc_mnc_part);
    
    uint16_t lac = (lai_bin[3] << 8) | lai_bin[4];
    
    return {mcc_mnc.first, mcc_mnc.second, lac};
}

std::vector<uint8_t> create_gsmtap_header(
    uint8_t version,
    uint8_t payload_type,
    uint8_t timeslot,
    uint16_t arfcn,
    int8_t signal_dbm,
    int8_t snr_db,
    uint32_t frame_number,
    uint8_t sub_type,
    uint8_t antenna_nr,
    uint8_t sub_slot,
    uint32_t device_sec,
    uint32_t device_usec,
    const std::map<uint16_t, std::vector<uint8_t>>& metadata
) {
    if (version == 2) {
        std::vector<uint8_t> header(16);
        
        header[0] = 2;           // Version
        header[1] = 4;           // Header Length (in 32-bit words)
        header[2] = payload_type;
        header[3] = timeslot;
        
        // ARFCN (network byte order)
        header[4] = (arfcn >> 8) & 0xff;
        header[5] = arfcn & 0xff;
        
        header[6] = signal_dbm;
        header[7] = snr_db;
        
        // Frame number (network byte order)
        header[8] = (frame_number >> 24) & 0xff;
        header[9] = (frame_number >> 16) & 0xff;
        header[10] = (frame_number >> 8) & 0xff;
        header[11] = frame_number & 0xff;
        
        header[12] = sub_type;
        header[13] = antenna_nr;
        header[14] = sub_slot;
        header[15] = 0; // Reserved
        
        return header;
    } else if (version == 3) {
        std::vector<uint8_t> header;
        uint16_t header_len = 8;
        
        // Add timestamp if provided
        if (device_sec > 0) {
            header_len += 16;
        }
        header_len += 8; // Channel number
        
        // Add metadata size
        for (const auto& kv : metadata) {
            header_len += 4 + kv.second.size();
        }
        
        // Pad to 32-bit boundary
        uint16_t padded_len = ((header_len + 3) / 4) * 4;
        
        header.resize(padded_len, 0);
        
        header[0] = 3;                           // Version
        header[1] = 0;                           // Reserved
        header[2] = (padded_len / 4) & 0xff;     // Header Length (low byte)
        header[3] = ((padded_len / 4) >> 8) & 0xff; // Header Length (high byte)
        header[4] = payload_type & 0xff;         // Type (low byte)
        header[5] = (payload_type >> 8) & 0xff;  // Type (high byte)
        header[6] = sub_type & 0xff;             // Subtype (low byte)
        header[7] = (sub_type >> 8) & 0xff;      // Subtype (high byte)
        
        size_t pos = 8;
        
        // Add timestamp metadata
        if (device_sec > 0) {
            const uint16_t PACKET_TIMESTAMP = 0x0000;
            // Tag
            header[pos++] = PACKET_TIMESTAMP & 0xff;
            header[pos++] = (PACKET_TIMESTAMP >> 8) & 0xff;
            // Length
            header[pos++] = 12 & 0xff;
            header[pos++] = (12 >> 8) & 0xff;
            // Timestamp (network byte order)
            uint64_t timestamp_ns = static_cast<uint64_t>(device_sec) * 1000000000ULL + 
                                   static_cast<uint64_t>(device_usec) * 1000ULL;
            for (int i = 7; i >= 0; i--) {
                header[pos++] = (timestamp_ns >> (i * 8)) & 0xff;
            }
            // Reserved
            header[pos++] = 0;
            header[pos++] = 0;
            header[pos++] = 0;
            header[pos++] = 0;
        }
        
        // Add channel number
        const uint16_t CHANNEL_NUMBER = 0x0002;
        header[pos++] = CHANNEL_NUMBER & 0xff;
        header[pos++] = (CHANNEL_NUMBER >> 8) & 0xff;
        header[pos++] = 4;  // Length
        header[pos++] = 0;
        // ARFCN (network byte order)
        header[pos++] = (arfcn >> 24) & 0xff;
        header[pos++] = (arfcn >> 16) & 0xff;
        header[pos++] = (arfcn >> 8) & 0xff;
        header[pos++] = arfcn & 0xff;
        
        // Add custom metadata
        for (const auto& kv : metadata) {
            header[pos++] = kv.first & 0xff;
            header[pos++] = (kv.first >> 8) & 0xff;
            header[pos++] = kv.second.size() & 0xff;
            header[pos++] = (kv.second.size() >> 8) & 0xff;
            std::copy(kv.second.begin(), kv.second.end(), header.begin() + pos);
            pos += kv.second.size();
        }
        
        return header;
    }
    
    return {};
}

std::vector<uint8_t> create_osmocore_logging_header(
    const std::chrono::system_clock::time_point& timestamp,
    const std::string& process_name,
    uint32_t pid,
    uint8_t level,
    const std::string& subsys_name,
    const std::string& filename,
    uint32_t line_number
) {
    std::vector<uint8_t> header(80, 0);
    
    auto time_t_val = std::chrono::system_clock::to_time_t(timestamp);
    auto duration = timestamp.time_since_epoch();
    auto microseconds = std::chrono::duration_cast<std::chrono::microseconds>(duration).count() % 1000000;
    
    // Timestamp seconds (network byte order)
    uint32_t sec = static_cast<uint32_t>(time_t_val);
    header[0] = (sec >> 24) & 0xff;
    header[1] = (sec >> 16) & 0xff;
    header[2] = (sec >> 8) & 0xff;
    header[3] = sec & 0xff;
    
    // Microseconds (network byte order)
    uint32_t usec = static_cast<uint32_t>(microseconds);
    header[4] = (usec >> 24) & 0xff;
    header[5] = (usec >> 16) & 0xff;
    header[6] = (usec >> 8) & 0xff;
    header[7] = usec & 0xff;
    
    // Process name (16 bytes)
    std::string proc_name = process_name.substr(0, 15);
    std::copy(proc_name.begin(), proc_name.end(), header.begin() + 8);
    
    // PID (network byte order)
    header[24] = (pid >> 24) & 0xff;
    header[25] = (pid >> 16) & 0xff;
    header[26] = (pid >> 8) & 0xff;
    header[27] = pid & 0xff;
    
    // Level
    header[28] = level;
    // 3 bytes padding (already zeroed)
    
    // Subsystem name (16 bytes)
    std::string sub_name = subsys_name.substr(0, 15);
    std::copy(sub_name.begin(), sub_name.end(), header.begin() + 32);
    
    // Filename (32 bytes)
    std::string fname = filename.substr(0, 31);
    std::copy(fname.begin(), fname.end(), header.begin() + 48);
    
    // Line number (network byte order)
    header[76] = (line_number >> 24) & 0xff;
    header[77] = (line_number >> 16) & 0xff;
    header[78] = (line_number >> 8) & 0xff;
    header[79] = line_number & 0xff;
    
    return header;
}

template<typename T>
std::string map_lookup_value(const std::map<T, std::string>& map, T val, bool include_val_in_true) {
    auto it = map.find(val);
    if (it != map.end()) {
        if (include_val_in_true) {
            std::stringstream ss;
            ss << it->second << " (0x" << std::hex << val << ")";
            return ss.str();
        } else {
            return it->second;
        }
    } else {
        std::stringstream ss;
        ss << "UNKNOWN (0x" << std::hex << val << ")";
        return ss.str();
    }
}

// Explicit template instantiations
template std::string map_lookup_value<uint8_t>(const std::map<uint8_t, std::string>&, uint8_t, bool);
template std::string map_lookup_value<uint16_t>(const std::map<uint16_t, std::string>&, uint16_t, bool);
template std::string map_lookup_value<uint32_t>(const std::map<uint32_t, std::string>&, uint32_t, bool);

} // namespace util