#ifndef LTE_LOG_PARSER_H
#define LTE_LOG_PARSER_H

#include <vector>
#include <string>
#include <cstdint>
#include <memory>
#include <chrono>
#include <map>
#include "util.h"
#include "common.h"

class DiagLteLogParser {
private:
    std::string display_format;
    bool gsmtapv3;
    std::map<uint32_t, std::vector<uint8_t>> rrc_segments;
    QcDiagLogHeader first_segment_item;

    // Signal strength parsing
    double parse_rsrp(uint16_t rsrp);
    double parse_rsrq(uint16_t rsrq);
    double parse_rssi(uint16_t rssi);

    // MAC helper functions
    std::vector<uint8_t> create_lte_mac_gsmtap_packet(
        const std::chrono::system_clock::time_point& pkt_ts,
        bool is_downlink,
        const std::map<std::string, uint32_t>& header,
        const std::vector<uint8_t>& body
    );

    // Subpacket parsing
    std::unique_ptr<ParseResult> parse_lte_mac_subpkt_v1(
        const QcDiagLogHeader& pkt_header,
        const std::vector<uint8_t>& pkt_body
    );

    std::unique_ptr<ParseResult> parse_lte_pdcp_subpkt_v1(
        const QcDiagLogHeader& pkt_header,
        const std::vector<uint8_t>& pkt_body
    );

    // ML1 serving cell response parsing
    std::string parse_lte_ml1_scell_meas_response_cell_v36(
        uint32_t cell_id,
        const std::vector<uint8_t>& cell_bytes,
        uint32_t rsrp_offset = 16,
        uint32_t snr_offset = 80,
        uint32_t sir_cinr_offset = 104
    );

    std::string parse_lte_ml1_scell_meas_response_cell_v48(
        uint32_t cell_id,
        const std::vector<uint8_t>& cell_bytes
    );

public:
    DiagLteLogParser();
    
    void update_parameters(const std::string& display_format, bool gsmtapv3);

    // Main parsing functions
    std::unique_ptr<ParseResult> parse_lte_ml1_scell_meas(
        const QcDiagLogHeader& header,
        const std::vector<uint8_t>& body
    );

    std::unique_ptr<ParseResult> parse_lte_ml1_ncell_meas(
        const QcDiagLogHeader& header,
        const std::vector<uint8_t>& body
    );

    std::unique_ptr<ParseResult> parse_lte_ml1_scell_meas_response(
        const QcDiagLogHeader& header,
        const std::vector<uint8_t>& body
    );

    std::unique_ptr<ParseResult> parse_lte_ml1_cell_info(
        const QcDiagLogHeader& header,
        const std::vector<uint8_t>& body
    );

    // MAC parsing functions
    std::unique_ptr<ParseResult> parse_lte_mac_rach_trigger(
        const QcDiagLogHeader& header,
        const std::vector<uint8_t>& body
    );

    std::unique_ptr<ParseResult> parse_lte_mac_rach_response(
        const QcDiagLogHeader& header,
        const std::vector<uint8_t>& body
    );

    std::unique_ptr<ParseResult> parse_lte_mac_dl_block(
        const QcDiagLogHeader& header,
        const std::vector<uint8_t>& body
    );

    std::unique_ptr<ParseResult> parse_lte_mac_ul_block(
        const QcDiagLogHeader& header,
        const std::vector<uint8_t>& body
    );

    // PDCP parsing functions
    std::unique_ptr<ParseResult> parse_lte_pdcp_dl_cip(
        const QcDiagLogHeader& header,
        const std::vector<uint8_t>& body
    );

    std::unique_ptr<ParseResult> parse_lte_pdcp_ul_cip(
        const QcDiagLogHeader& header,
        const std::vector<uint8_t>& body
    );

    std::unique_ptr<ParseResult> parse_lte_pdcp_dl_srb_int(
        const QcDiagLogHeader& header,
        const std::vector<uint8_t>& body
    );

    std::unique_ptr<ParseResult> parse_lte_pdcp_ul_srb_int(
        const QcDiagLogHeader& header,
        const std::vector<uint8_t>& body
    );

    // RRC parsing functions
    std::unique_ptr<ParseResult> parse_lte_rrc(
        const QcDiagLogHeader& header,
        const std::vector<uint8_t>& body
    );

    std::unique_ptr<ParseResult> parse_lte_mib(
        const QcDiagLogHeader& header,
        const std::vector<uint8_t>& body
    );

    std::unique_ptr<ParseResult> parse_lte_rrc_cell_info(
        const QcDiagLogHeader& header,
        const std::vector<uint8_t>& body
    );

    // NAS parsing functions
    std::unique_ptr<ParseResult> parse_lte_nas(
        const QcDiagLogHeader& header,
        const std::vector<uint8_t>& body,
        bool plain = false
    );
};

#endif