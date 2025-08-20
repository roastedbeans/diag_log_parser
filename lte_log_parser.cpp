#include "lte_log_parser.h"
#include "diagcmd.h"
#include <cstring>
#include <sstream>
#include <iomanip>
#include <iostream>
#include <ctime>

DiagLteLogParser::DiagLteLogParser() : display_format("x"), gsmtapv3(false) {}

void DiagLteLogParser::update_parameters(const std::string& display_format, bool gsmtapv3) {
    this->display_format = display_format;
    this->gsmtapv3 = gsmtapv3;
}

double DiagLteLogParser::parse_rsrp(uint16_t rsrp) {
    return -180.0 + rsrp * 0.0625;
}

double DiagLteLogParser::parse_rsrq(uint16_t rsrq) {
    return -30.0 + rsrq * 0.0625;
}

double DiagLteLogParser::parse_rssi(uint16_t rssi) {
    return -110.0 + rssi * 0.0625;
}

std::unique_ptr<ParseResult> DiagLteLogParser::parse_lte_ml1_scell_meas(
    const QcDiagLogHeader& header,
    const std::vector<uint8_t>& body) {
    
    auto result = std::make_unique<ParseResult>();
    result->timestamp = util::parse_qxdm_ts(header.timestamp);
    
    if (body.size() < 32) {
        return nullptr;
    }
    
    uint8_t version = body[0];
    if (version != 4 && version != 5) {
        std::cout << "Unknown LTE ML1 Serving Cell Meas packet version: " << (int)version << std::endl;
        return nullptr;
    }
    
    uint32_t earfcn, pci_serv_layer_prio;
    uint32_t meas_rsrp, avg_rsrp, rsrq, rssi;
    
    if (version == 4) {
        std::memcpy(&earfcn, &body[4], 2);
        std::memcpy(&pci_serv_layer_prio, &body[6], 2);
        std::memcpy(&meas_rsrp, &body[12], 4);
        std::memcpy(&avg_rsrp, &body[16], 4);
        std::memcpy(&rsrq, &body[20], 4);
        std::memcpy(&rssi, &body[24], 4);
    } else { // version 5
        std::memcpy(&earfcn, &body[4], 4);
        std::memcpy(&pci_serv_layer_prio, &body[8], 2);
        std::memcpy(&meas_rsrp, &body[16], 4);
        std::memcpy(&avg_rsrp, &body[20], 4);
        std::memcpy(&rsrq, &body[24], 4);
        std::memcpy(&rssi, &body[28], 4);
    }
    
    uint16_t pci = pci_serv_layer_prio & 0x1ff; // 9 bits
    uint16_t meas_rsrp_val = meas_rsrp & 0xfff;
    uint16_t meas_rsrq_val = (rsrq >> 0) & 0x3ff;
    uint16_t meas_rssi_val = (rssi >> 10) & 0x7ff;
    
    double real_rsrp = parse_rsrp(meas_rsrp_val);
    double real_rsrq = parse_rsrq(meas_rsrq_val);
    double real_rssi = parse_rssi(meas_rssi_val);
    
    std::stringstream ss;
    ss << "LTE SCell: EARFCN: " << earfcn 
       << ", PCI: " << std::setw(3) << pci 
       << ", Measured RSRP: " << std::fixed << std::setprecision(2) << real_rsrp
       << ", Measured RSSI: " << std::fixed << std::setprecision(2) << real_rssi
       << ", Measured RSRQ: " << std::fixed << std::setprecision(2) << real_rsrq;
    
    result->stdout_msg = ss.str();
    return result;
}

std::unique_ptr<ParseResult> DiagLteLogParser::parse_lte_ml1_ncell_meas(
    const QcDiagLogHeader& header,
    const std::vector<uint8_t>& body) {
    
    auto result = std::make_unique<ParseResult>();
    result->timestamp = util::parse_qxdm_ts(header.timestamp);
    
    if (body.size() < 8) {
        return nullptr;
    }
    
    uint8_t version = body[0];
    if (version != 4 && version != 5) {
        std::cout << "Unknown LTE ML1 Neighbor Meas packet version: " << (int)version << std::endl;
        return nullptr;
    }
    
    uint32_t earfcn, q_rxlevmin_n_cells;
    size_t pos = 0;
    
    if (version == 4) {
        std::memcpy(&earfcn, &body[4], 2);
        std::memcpy(&q_rxlevmin_n_cells, &body[6], 2);
        pos = 8;
    } else { // version 5
        std::memcpy(&earfcn, &body[4], 4);
        std::memcpy(&q_rxlevmin_n_cells, &body[8], 4);
        pos = 12;
    }
    
    uint8_t q_rxlevmin = q_rxlevmin_n_cells & 0x3f;
    uint8_t n_cells = q_rxlevmin_n_cells >> 6;
    
    std::stringstream ss;
    ss << "LTE NCell: EARFCN: " << earfcn << ", number of cells: " << (int)n_cells << "\n";
    
    for (int i = 0; i < n_cells && pos + 32 <= body.size(); i++) {
        std::vector<uint8_t> n_cell_pkt(body.begin() + pos, body.begin() + pos + 32);
        
        uint32_t val0, val1, val2, val3;
        std::memcpy(&val0, &n_cell_pkt[0], 4);
        std::memcpy(&val1, &n_cell_pkt[4], 4);
        std::memcpy(&val2, &n_cell_pkt[8], 4);
        std::memcpy(&val3, &n_cell_pkt[12], 4);
        
        uint16_t n_pci = val0 & 0x1ff;
        uint16_t n_meas_rssi = (val0 >> 9) & 0x7ff;
        uint16_t n_meas_rsrp = (val0 >> 20) & 0xfff;
        uint16_t n_avg_rsrp = (val1 >> 12) & 0xfff;
        uint16_t n_meas_rsrq = (val2 >> 12) & 0x3ff;
        
        double n_real_rsrp = parse_rsrp(n_meas_rsrp);
        double n_real_rssi = parse_rssi(n_meas_rssi);
        double n_real_rsrq = parse_rsrq(n_meas_rsrq);
        
        ss << "└── Neighbor cell " << i << ": PCI: " << std::setw(3) << n_pci 
           << ", RSRP: " << std::fixed << std::setprecision(2) << n_real_rsrp
           << ", RSSI: " << std::fixed << std::setprecision(2) << n_real_rssi
           << ", RSRQ: " << std::fixed << std::setprecision(2) << n_real_rsrq << "\n";
        
        pos += 32;
    }
    
    result->stdout_msg = ss.str();
    if (!result->stdout_msg.empty() && result->stdout_msg.back() == '\n') {
        result->stdout_msg.pop_back();
    }
    
    return result;
}

std::unique_ptr<ParseResult> DiagLteLogParser::parse_lte_ml1_cell_info(
    const QcDiagLogHeader& header,
    const std::vector<uint8_t>& body) {
    
    auto result = std::make_unique<ParseResult>();
    result->timestamp = util::parse_qxdm_ts(header.timestamp);
    result->layer = "rrc";
    
    if (body.size() < 32) {
        return nullptr;
    }
    
    uint8_t version = body[0];
    std::map<uint16_t, double> prb_to_mhz = {
        {6, 1.4}, {15, 3}, {25, 5}, {50, 10}, {75, 15}, {100, 20}
    };
    
    uint16_t dl_bandwidth, pci, tx_antenna;
    uint32_t sfn, earfcn, pci_pbch_phich, mib_bytes;
    
    if (version == 1) {
        std::memcpy(&dl_bandwidth, &body[1], 2);
        std::memcpy(&sfn, &body[3], 2);
        std::memcpy(&earfcn, &body[5], 2);
        std::memcpy(&pci_pbch_phich, &body[7], 4);
        std::memcpy(&mib_bytes, &body[19], 4);
        tx_antenna = body[31];
    } else if (version == 2) {
        std::memcpy(&dl_bandwidth, &body[1], 2);
        std::memcpy(&sfn, &body[3], 4);
        std::memcpy(&earfcn, &body[7], 4);
        std::memcpy(&pci_pbch_phich, &body[11], 4);
        std::memcpy(&mib_bytes, &body[23], 4);
        tx_antenna = body[35];
    } else {
        std::cout << "Unknown LTE ML1 cell info packet version: " << (int)version << std::endl;
        return nullptr;
    }
    
    pci = pci_pbch_phich & 0x1ff; // 9 bits
    
    // Create MIB payload (first 3 bytes of mib_bytes in network order)
    std::vector<uint8_t> mib_payload(3);
    mib_payload[0] = (mib_bytes >> 24) & 0xff;
    mib_payload[1] = (mib_bytes >> 16) & 0xff;
    mib_payload[2] = (mib_bytes >> 8) & 0xff;
    
    std::stringstream ss;
    if (prb_to_mhz.find(dl_bandwidth) != prb_to_mhz.end()) {
        ss << "LTE ML1 Cell Info: EARFCN: " << earfcn << ", PCI: " << pci 
           << ", Bandwidth: " << prb_to_mhz[dl_bandwidth] << " MHz, Num antennas: " << tx_antenna;
    } else {
        ss << "LTE ML1 Cell Info: EARFCN: " << earfcn << ", PCI: " << pci 
           << ", Bandwidth: " << dl_bandwidth << " PRBs, Num antennas: " << tx_antenna;
    }
    
    result->stdout_msg = ss.str();
    
    // Create GSMTAP packet
    auto ts_sec = std::chrono::duration_cast<std::chrono::seconds>(
        result->timestamp.time_since_epoch()).count();
    auto ts_usec = std::chrono::duration_cast<std::chrono::microseconds>(
        result->timestamp.time_since_epoch()).count() % 1000000;
    
    std::map<uint16_t, std::vector<uint8_t>> metadata;
    if (gsmtapv3) {
        // Add PCI metadata
        std::vector<uint8_t> pci_data(2);
        pci_data[0] = pci & 0xff;
        pci_data[1] = (pci >> 8) & 0xff;
        metadata[static_cast<uint16_t>(util::gsmtapv3_metadata_tags::BSIC_PSC_PCI)] = pci_data;
        
        // Add SFN metadata
        std::vector<uint8_t> sfn_data(2);
        sfn_data[0] = sfn & 0xff;
        sfn_data[1] = (sfn >> 8) & 0xff;
        metadata[static_cast<uint16_t>(util::gsmtapv3_metadata_tags::SFN)] = sfn_data;
    }
    
    auto gsmtap_hdr = util::create_gsmtap_header(
        gsmtapv3 ? 3 : 2,
        gsmtapv3 ? static_cast<uint8_t>(util::gsmtapv3_types::LTE_RRC) : static_cast<uint8_t>(util::gsmtap_type::LTE_RRC),
        0, // timeslot
        earfcn,
        0, 0, // signal/snr
        sfn,
        gsmtapv3 ? static_cast<uint8_t>(util::gsmtapv3_lte_rrc_types::BCCH_BCH) : static_cast<uint8_t>(util::gsmtap_lte_rrc_types::BCCH_BCH),
        0, 0, // antenna/subslot
        ts_sec, ts_usec,
        metadata
    );
    
    std::vector<uint8_t> packet;
    packet.insert(packet.end(), gsmtap_hdr.begin(), gsmtap_hdr.end());
    packet.insert(packet.end(), mib_payload.begin(), mib_payload.end());
    
    result->cp_packets.push_back(packet);
    return result;
}

std::unique_ptr<ParseResult> DiagLteLogParser::parse_lte_rrc(
    const QcDiagLogHeader& header,
    const std::vector<uint8_t>& body) {
    
    auto result = std::make_unique<ParseResult>();
    result->layer = "rrc";
    result->timestamp = util::parse_qxdm_ts(header.timestamp);
    
    if (body.size() < 19) {
        return nullptr;
    }
    
    uint8_t version = body[0];
    uint16_t pci, sfn_subfn;
    uint32_t earfcn;
    uint8_t pdu_num;
    uint16_t len;
    std::vector<uint8_t> msg_content;
    
    if (version >= 8) {
        std::memcpy(&pci, &body[4], 2);
        std::memcpy(&earfcn, &body[6], 4);
        std::memcpy(&sfn_subfn, &body[10], 2);
        pdu_num = body[12];
        std::memcpy(&len, &body[17], 2);
        msg_content.assign(body.begin() + 19, body.end());
    } else {
        std::cout << "Unsupported RRC OTA packet version: " << (int)version << std::endl;
        return nullptr;
    }
    
    if (len != msg_content.size()) {
        std::cout << "RRC message length mismatch: expected " << len << ", got " << msg_content.size() << std::endl;
        return nullptr;
    }
    
    // Extract SFN and SubFN
    uint8_t subfn = sfn_subfn & 0xf;
    uint16_t sfn = sfn_subfn >> 4;
    
    // Determine RRC message type based on version and pdu_num
    std::map<uint8_t, std::pair<util::gsmtap_lte_rrc_types, util::gsmtapv3_lte_rrc_types>> rrc_subtype_map;
    
    if (version >= 19) {
        rrc_subtype_map = {
            {1, {util::gsmtap_lte_rrc_types::BCCH_BCH, util::gsmtapv3_lte_rrc_types::BCCH_BCH}},
            {3, {util::gsmtap_lte_rrc_types::BCCH_DL_SCH, util::gsmtapv3_lte_rrc_types::BCCH_DL_SCH}},
            {6, {util::gsmtap_lte_rrc_types::MCCH, util::gsmtapv3_lte_rrc_types::MCCH}},
            {7, {util::gsmtap_lte_rrc_types::PCCH, util::gsmtapv3_lte_rrc_types::PCCH}},
            {8, {util::gsmtap_lte_rrc_types::DL_CCCH, util::gsmtapv3_lte_rrc_types::DL_CCCH}},
            {9, {util::gsmtap_lte_rrc_types::DL_DCCH, util::gsmtapv3_lte_rrc_types::DL_DCCH}},
            {10, {util::gsmtap_lte_rrc_types::UL_CCCH, util::gsmtapv3_lte_rrc_types::UL_CCCH}},
            {11, {util::gsmtap_lte_rrc_types::UL_DCCH, util::gsmtapv3_lte_rrc_types::UL_DCCH}}
        };
    } else {
        rrc_subtype_map = {
            {1, {util::gsmtap_lte_rrc_types::BCCH_BCH, util::gsmtapv3_lte_rrc_types::BCCH_BCH}},
            {2, {util::gsmtap_lte_rrc_types::BCCH_DL_SCH, util::gsmtapv3_lte_rrc_types::BCCH_DL_SCH}},
            {3, {util::gsmtap_lte_rrc_types::MCCH, util::gsmtapv3_lte_rrc_types::MCCH}},
            {4, {util::gsmtap_lte_rrc_types::PCCH, util::gsmtapv3_lte_rrc_types::PCCH}},
            {5, {util::gsmtap_lte_rrc_types::DL_CCCH, util::gsmtapv3_lte_rrc_types::DL_CCCH}},
            {6, {util::gsmtap_lte_rrc_types::DL_DCCH, util::gsmtapv3_lte_rrc_types::DL_DCCH}},
            {7, {util::gsmtap_lte_rrc_types::UL_CCCH, util::gsmtapv3_lte_rrc_types::UL_CCCH}},
            {8, {util::gsmtap_lte_rrc_types::UL_DCCH, util::gsmtapv3_lte_rrc_types::UL_DCCH}}
        };
    }
    
    auto it = rrc_subtype_map.find(pdu_num);
    if (it == rrc_subtype_map.end()) {
        std::cout << "Unknown RRC PDU type: " << (int)pdu_num << " for version " << (int)version << std::endl;
        return nullptr;
    }
    
    auto ts_sec = std::chrono::duration_cast<std::chrono::seconds>(
        result->timestamp.time_since_epoch()).count();
    auto ts_usec = std::chrono::duration_cast<std::chrono::microseconds>(
        result->timestamp.time_since_epoch()).count() % 1000000;
    
    std::map<uint16_t, std::vector<uint8_t>> metadata;
    if (gsmtapv3) {
        // Add PCI metadata
        std::vector<uint8_t> pci_data(2);
        pci_data[0] = pci & 0xff;
        pci_data[1] = (pci >> 8) & 0xff;
        metadata[static_cast<uint16_t>(util::gsmtapv3_metadata_tags::BSIC_PSC_PCI)] = pci_data;
        
        // Add SFN metadata
        std::vector<uint8_t> sfn_data(2);
        sfn_data[0] = sfn & 0xff;
        sfn_data[1] = (sfn >> 8) & 0xff;
        metadata[static_cast<uint16_t>(util::gsmtapv3_metadata_tags::SFN)] = sfn_data;
        
        // Add SubFN metadata
        std::vector<uint8_t> subfn_data(1);
        subfn_data[0] = subfn;
        metadata[static_cast<uint16_t>(util::gsmtapv3_metadata_tags::SUBFN)] = subfn_data;
    }
    
    auto gsmtap_hdr = util::create_gsmtap_header(
        gsmtapv3 ? 3 : 2,
        gsmtapv3 ? static_cast<uint8_t>(util::gsmtapv3_types::LTE_RRC) : static_cast<uint8_t>(util::gsmtap_type::LTE_RRC),
        0, // timeslot
        earfcn,
        0, 0, // signal/snr
        sfn,
        gsmtapv3 ? static_cast<uint8_t>(it->second.second) : static_cast<uint8_t>(it->second.first),
        0, 0, // antenna/subslot
        ts_sec, ts_usec,
        metadata
    );
    
    std::vector<uint8_t> packet;
    packet.insert(packet.end(), gsmtap_hdr.begin(), gsmtap_hdr.end());
    packet.insert(packet.end(), msg_content.begin(), msg_content.end());
    
    result->cp_packets.push_back(packet);
    return result;
}

std::unique_ptr<ParseResult> DiagLteLogParser::parse_lte_rrc_cell_info(
    const QcDiagLogHeader& header,
    const std::vector<uint8_t>& body) {
    
    auto result = std::make_unique<ParseResult>();
    result->timestamp = util::parse_qxdm_ts(header.timestamp);
    
    if (body.size() < 25) {
        return nullptr;
    }
    
    uint8_t version = body[0];
    if (version != 2 && version != 3) {
        std::cout << "Unknown LTE RRC cell info packet version: " << (int)version << std::endl;
        return nullptr;
    }
    
    uint16_t pci;
    uint32_t dl_earfcn, ul_earfcn;
    uint8_t dl_bw, ul_bw;
    uint32_t cell_id;
    uint16_t tac;
    uint32_t band;
    uint16_t mcc;
    uint8_t mnc_digit;
    uint16_t mnc;
    uint8_t allowed_access;
    
    if (version == 2) {
        std::memcpy(&pci, &body[1], 2);
        std::memcpy(&dl_earfcn, &body[3], 2);
        std::memcpy(&ul_earfcn, &body[5], 2);
        dl_bw = body[7];
        ul_bw = body[8];
        std::memcpy(&cell_id, &body[9], 4);
        std::memcpy(&tac, &body[13], 2);
        std::memcpy(&band, &body[15], 4);
        std::memcpy(&mcc, &body[19], 2);
        mnc_digit = body[21];
        std::memcpy(&mnc, &body[22], 2);
        allowed_access = body[24];
    } else { // version 3
        std::memcpy(&pci, &body[1], 2);
        std::memcpy(&dl_earfcn, &body[3], 4);
        std::memcpy(&ul_earfcn, &body[7], 4);
        dl_bw = body[11];
        ul_bw = body[12];
        std::memcpy(&cell_id, &body[13], 4);
        std::memcpy(&tac, &body[17], 2);
        std::memcpy(&band, &body[19], 4);
        std::memcpy(&mcc, &body[23], 2);
        mnc_digit = body[25];
        std::memcpy(&mnc, &body[26], 2);
        allowed_access = body[28];
    }
    
    std::map<uint8_t, double> prb_to_mhz = {
        {6, 1.4}, {15, 3}, {25, 5}, {50, 10}, {75, 15}, {100, 20}
    };
    
    std::stringstream ss;
    
    std::string bw_str;
    if (prb_to_mhz.find(dl_bw) != prb_to_mhz.end() && prb_to_mhz.find(ul_bw) != prb_to_mhz.end()) {
        bw_str = std::to_string(prb_to_mhz[dl_bw]) + "/" + std::to_string(prb_to_mhz[ul_bw]) + " MHz";
    } else {
        bw_str = std::to_string(dl_bw) + "/" + std::to_string(ul_bw) + " PRBs";
    }
    
    std::string tac_cid_fmt;
    if (display_format == "d") {
        tac_cid_fmt = "TAC/CID: " + std::to_string(tac) + "/" + std::to_string(cell_id);
    } else if (display_format == "x") {
        ss << std::hex;
        tac_cid_fmt = "xTAC/xCID: " + std::to_string(tac) + "/" + std::to_string(cell_id);
        ss << std::dec;
    } else if (display_format == "b") {
        tac_cid_fmt = "TAC/CID: " + std::to_string(tac) + "/" + std::to_string(cell_id) + 
                     " (0x" + std::to_string(tac) + "/0x" + std::to_string(cell_id) + ")";
    }
    
    ss << "LTE RRC SCell Info: EARFCN: " << dl_earfcn << "/" << ul_earfcn 
       << ", Band: " << band << ", Bandwidth: " << bw_str 
       << ", PCI: " << pci << ", MCC: " << mcc;
    
    if (mnc_digit == 2) {
        ss << ", MNC: " << std::setfill('0') << std::setw(2) << mnc;
    } else if (mnc_digit == 3) {
        ss << ", MNC: " << std::setfill('0') << std::setw(3) << mnc;
    } else {
        ss << ", MNC: " << mnc;
    }
    
    ss << ", " << tac_cid_fmt;
    
    result->stdout_msg = ss.str();
    return result;
}

// Stub implementations for remaining functions
std::unique_ptr<ParseResult> DiagLteLogParser::parse_lte_ml1_scell_meas_response(
    const QcDiagLogHeader& header,
    const std::vector<uint8_t>& body) {
    
    auto result = std::make_unique<ParseResult>();
    result->timestamp = util::parse_qxdm_ts(header.timestamp);
    result->stdout_msg = "LTE ML1 SCell Meas Response: [Not implemented]";
    return result;
}

std::unique_ptr<ParseResult> DiagLteLogParser::parse_lte_mac_rach_trigger(
    const QcDiagLogHeader& header,
    const std::vector<uint8_t>& body) {
    
    auto result = std::make_unique<ParseResult>();
    result->timestamp = util::parse_qxdm_ts(header.timestamp);
    result->stdout_msg = "LTE MAC RACH Trigger: [Not implemented]";
    return result;
}

std::unique_ptr<ParseResult> DiagLteLogParser::parse_lte_mac_rach_response(
    const QcDiagLogHeader& header,
    const std::vector<uint8_t>& body) {
    
    auto result = std::make_unique<ParseResult>();
    result->timestamp = util::parse_qxdm_ts(header.timestamp);
    result->stdout_msg = "LTE MAC RACH Response: [Not implemented]";
    return result;
}

std::unique_ptr<ParseResult> DiagLteLogParser::parse_lte_mac_dl_block(
    const QcDiagLogHeader& header,
    const std::vector<uint8_t>& body) {
    
    auto result = std::make_unique<ParseResult>();
    result->timestamp = util::parse_qxdm_ts(header.timestamp);
    result->stdout_msg = "LTE MAC DL Block: [Not implemented]";
    return result;
}

std::unique_ptr<ParseResult> DiagLteLogParser::parse_lte_mac_ul_block(
    const QcDiagLogHeader& header,
    const std::vector<uint8_t>& body) {
    
    auto result = std::make_unique<ParseResult>();
    result->timestamp = util::parse_qxdm_ts(header.timestamp);
    result->stdout_msg = "LTE MAC UL Block: [Not implemented]";
    return result;
}

std::unique_ptr<ParseResult> DiagLteLogParser::parse_lte_pdcp_dl_cip(
    const QcDiagLogHeader& header,
    const std::vector<uint8_t>& body) {
    
    auto result = std::make_unique<ParseResult>();
    result->timestamp = util::parse_qxdm_ts(header.timestamp);
    result->stdout_msg = "LTE PDCP DL Cipher: [Not implemented]";
    return result;
}

std::unique_ptr<ParseResult> DiagLteLogParser::parse_lte_pdcp_ul_cip(
    const QcDiagLogHeader& header,
    const std::vector<uint8_t>& body) {
    
    auto result = std::make_unique<ParseResult>();
    result->timestamp = util::parse_qxdm_ts(header.timestamp);
    result->stdout_msg = "LTE PDCP UL Cipher: [Not implemented]";
    return result;
}

std::unique_ptr<ParseResult> DiagLteLogParser::parse_lte_pdcp_dl_srb_int(
    const QcDiagLogHeader& header,
    const std::vector<uint8_t>& body) {
    
    auto result = std::make_unique<ParseResult>();
    result->timestamp = util::parse_qxdm_ts(header.timestamp);
    result->stdout_msg = "LTE PDCP DL SRB Integrity: [Not implemented]";
    return result;
}

std::unique_ptr<ParseResult> DiagLteLogParser::parse_lte_pdcp_ul_srb_int(
    const QcDiagLogHeader& header,
    const std::vector<uint8_t>& body) {
    
    auto result = std::make_unique<ParseResult>();
    result->timestamp = util::parse_qxdm_ts(header.timestamp);
    result->stdout_msg = "LTE PDCP UL SRB Integrity: [Not implemented]";
    return result;
}

std::unique_ptr<ParseResult> DiagLteLogParser::parse_lte_mib(
    const QcDiagLogHeader& header,
    const std::vector<uint8_t>& body) {
    
    auto result = std::make_unique<ParseResult>();
    result->timestamp = util::parse_qxdm_ts(header.timestamp);
    
    if (body.size() < 10) {
        return nullptr;
    }
    
    uint8_t version = body[0];
    std::map<uint8_t, double> prb_to_mhz = {
        {6, 1.4}, {15, 3}, {25, 5}, {50, 10}, {75, 15}, {100, 20}
    };
    
    uint16_t pci;
    uint32_t earfcn, sfn;
    uint8_t tx_antenna, bandwidth;
    
    if (version == 1) {
        std::memcpy(&pci, &body[1], 2);
        std::memcpy(&earfcn, &body[3], 2);
        std::memcpy(&sfn, &body[5], 2);
        tx_antenna = body[7];
        bandwidth = body[8];
    } else if (version == 2) {
        std::memcpy(&pci, &body[1], 2);
        std::memcpy(&earfcn, &body[3], 4);
        std::memcpy(&sfn, &body[7], 2);
        tx_antenna = body[9];
        bandwidth = body[10];
    } else if (version == 17) {
        std::memcpy(&pci, &body[1], 2);
        std::memcpy(&earfcn, &body[3], 4);
        std::memcpy(&sfn, &body[7], 2);
        tx_antenna = body[17];
        result->stdout_msg = "LTE MIB-NB Info: EARFCN: " + std::to_string(earfcn) + 
                           ", SFN: " + std::to_string(sfn) + 
                           ", TX antennas: " + std::to_string(tx_antenna);
        return result;
    } else {
        std::cout << "Unknown LTE MIB packet version: " << (int)version << std::endl;
        return nullptr;
    }
    
    std::stringstream ss;
    if (prb_to_mhz.find(bandwidth) != prb_to_mhz.end()) {
        ss << "LTE MIB Info: EARFCN: " << earfcn << ", SFN: " << std::setw(4) << sfn 
           << ", Bandwidth: " << prb_to_mhz[bandwidth] << " MHz, TX antennas: " << (int)tx_antenna;
    } else {
        ss << "LTE MIB Info: EARFCN: " << earfcn << ", SFN: " << std::setw(4) << sfn 
           << ", Bandwidth: " << (int)bandwidth << " PRBs, TX antennas: " << (int)tx_antenna;
    }
    
    result->stdout_msg = ss.str();
    return result;
}

std::unique_ptr<ParseResult> DiagLteLogParser::parse_lte_nas(
    const QcDiagLogHeader& header,
    const std::vector<uint8_t>& body,
    bool plain) {
    
    auto result = std::make_unique<ParseResult>();
    result->layer = "nas";
    result->timestamp = util::parse_qxdm_ts(header.timestamp);
    
    if (body.size() < 4) {
        return nullptr;
    }
    
    uint8_t version = body[0];
    std::vector<uint8_t> msg_content(body.begin() + 4, body.end());
    
    auto ts_sec = std::chrono::duration_cast<std::chrono::seconds>(
        result->timestamp.time_since_epoch()).count();
    auto ts_usec = std::chrono::duration_cast<std::chrono::microseconds>(
        result->timestamp.time_since_epoch()).count() % 1000000;
    
    std::map<uint16_t, std::vector<uint8_t>> metadata;
    auto gsmtap_hdr = util::create_gsmtap_header(
        gsmtapv3 ? 3 : 2,
        gsmtapv3 ? static_cast<uint8_t>(util::gsmtapv3_types::NAS_EPS) : static_cast<uint8_t>(util::gsmtap_type::LTE_NAS),
        0, // timeslot
        0, // arfcn
        0, 0, // signal/snr
        0, // frame_number
        plain ? 0 : 1, // sub_type
        0, 0, // antenna/subslot
        ts_sec, ts_usec,
        metadata
    );
    
    std::vector<uint8_t> packet;
    packet.insert(packet.end(), gsmtap_hdr.begin(), gsmtap_hdr.end());
    packet.insert(packet.end(), msg_content.begin(), msg_content.end());
    
    result->cp_packets.push_back(packet);
    return result;
}

// Helper function implementations
std::vector<uint8_t> DiagLteLogParser::create_lte_mac_gsmtap_packet(
    const std::chrono::system_clock::time_point& pkt_ts,
    bool is_downlink,
    const std::map<std::string, uint32_t>& header,
    const std::vector<uint8_t>& body) {
    
    auto ts_sec = std::chrono::duration_cast<std::chrono::seconds>(
        pkt_ts.time_since_epoch()).count();
    auto ts_usec = std::chrono::duration_cast<std::chrono::microseconds>(
        pkt_ts.time_since_epoch()).count() % 1000000;
    
    // Create MAC header for Wireshark
    std::vector<uint8_t> mac_hdr = {
        static_cast<uint8_t>(util::mac_lte_radio_types::FDD_RADIO),
        static_cast<uint8_t>(is_downlink ? util::mac_lte_direction_types::DIRECTION_DOWNLINK : 
                                          util::mac_lte_direction_types::DIRECTION_UPLINK),
        0, // rnti_type
        static_cast<uint8_t>(util::mac_lte_tags::MAC_LTE_FRAME_SUBFRAME_TAG)
    };
    
    // Add frame/subframe info
    if (header.find("sfn") != header.end() && header.find("subfn") != header.end()) {
        uint16_t frame_subfn = (header.at("sfn") << 4) | header.at("subfn");
        mac_hdr.push_back((frame_subfn >> 8) & 0xff);
        mac_hdr.push_back(frame_subfn & 0xff);
    } else {
        mac_hdr.push_back(0);
        mac_hdr.push_back(0);
    }
    
    mac_hdr.push_back(static_cast<uint8_t>(util::mac_lte_tags::MAC_LTE_PAYLOAD_TAG));
    
    std::map<uint16_t, std::vector<uint8_t>> metadata;
    auto gsmtap_hdr = util::create_gsmtap_header(
        2, // version
        static_cast<uint8_t>(util::gsmtap_type::LTE_MAC),
        0, // timeslot
        0, // arfcn
        0, 0, // signal/snr
        0, // frame_number
        0, // sub_type
        0, 0, // antenna/subslot
        ts_sec, ts_usec,
        metadata
    );
    
    std::vector<uint8_t> packet;
    packet.insert(packet.end(), gsmtap_hdr.begin(), gsmtap_hdr.end());
    packet.insert(packet.end(), mac_hdr.begin(), mac_hdr.end());
    packet.insert(packet.end(), body.begin(), body.end());
    
    return packet;
}

std::unique_ptr<ParseResult> DiagLteLogParser::parse_lte_mac_subpkt_v1(
    const QcDiagLogHeader& pkt_header,
    const std::vector<uint8_t>& pkt_body) {
    
    auto result = std::make_unique<ParseResult>();
    result->layer = "mac";
    result->timestamp = util::parse_qxdm_ts(pkt_header.timestamp);
    result->stdout_msg = "LTE MAC Subpacket v1: [Not fully implemented]";
    return result;
}

std::unique_ptr<ParseResult> DiagLteLogParser::parse_lte_pdcp_subpkt_v1(
    const QcDiagLogHeader& pkt_header,
    const std::vector<uint8_t>& pkt_body) {
    
    auto result = std::make_unique<ParseResult>();
    result->layer = "pdcp";
    result->timestamp = util::parse_qxdm_ts(pkt_header.timestamp);
    result->stdout_msg = "LTE PDCP Subpacket v1: [Not fully implemented]";
    return result;
}

std::string DiagLteLogParser::parse_lte_ml1_scell_meas_response_cell_v36(
    uint32_t cell_id,
    const std::vector<uint8_t>& cell_bytes,
    uint32_t rsrp_offset,
    uint32_t snr_offset,
    uint32_t sir_cinr_offset) {
    
    if (cell_bytes.size() < rsrp_offset + 48) {
        return "Cell " + std::to_string(cell_id) + ": [Insufficient data]";
    }
    
    uint16_t interim[3];
    std::memcpy(&interim[0], &cell_bytes[0], 2);
    std::memcpy(&interim[1], &cell_bytes[2], 2);
    std::memcpy(&interim[2], &cell_bytes[4], 2);
    
    uint16_t pci = interim[0] & 0x1ff;
    uint16_t scell_idx = (interim[0] >> 9) & 0x7;
    uint16_t is_scell = (interim[0] >> 12) & 0x1;
    uint16_t sfn = interim[2] & 0x3ff;
    uint16_t subfn = (interim[2] >> 10) & 0xf;
    
    return "LTE ML1 SCell Meas Response (Cell " + std::to_string(cell_id) + 
           "): PCI: " + std::to_string(pci) + 
           ", SFN/SubFN: " + std::to_string(sfn) + "/" + std::to_string(subfn) + 
           ", Serving cell index: " + std::to_string(scell_idx) + 
           ", is_serving_cell: " + std::to_string(is_scell) + "\n";
}

std::string DiagLteLogParser::parse_lte_ml1_scell_meas_response_cell_v48(
    uint32_t cell_id,
    const std::vector<uint8_t>& cell_bytes) {
    
    return parse_lte_ml1_scell_meas_response_cell_v36(cell_id, cell_bytes, 16, 92, 116);
}