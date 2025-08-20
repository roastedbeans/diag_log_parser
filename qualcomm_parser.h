#ifndef QUALCOMM_PARSER_H
#define QUALCOMM_PARSER_H

#include <vector>
#include <string>
#include <cstdint>
#include <memory>
#include <map>
#include <functional>
#include <chrono>
#include "util.h"
#include "diagcmd.h"
#include "common.h"

// Forward declarations
class DiagLteLogParser;
class FileIO;

class QualcommParser {
private:
    // Configuration
    FileIO* io_device;
    bool check_crc;
    std::string display_format;
    bool gsmtapv3;

    // LTE parser instance
    std::unique_ptr<DiagLteLogParser> lte_parser;

    // Processing function map for LTE logs only
    std::map<uint16_t, std::function<std::unique_ptr<ParseResult>(const QcDiagLogHeader&, const std::vector<uint8_t>&)>> process;

    // Internal parsing functions
    std::unique_ptr<ParseResult> parse_diag_version(const std::vector<uint8_t>& pkt);
    std::unique_ptr<ParseResult> parse_diag_log_config(const std::vector<uint8_t>& pkt);
    std::unique_ptr<ParseResult> parse_diag_ext_build_id(const std::vector<uint8_t>& pkt);

    // Utility functions
    void register_lte_processors();

public:
    QualcommParser();
    ~QualcommParser();

    // Configuration
    void set_io_device(FileIO* device);

    // Main parsing functions
    std::unique_ptr<ParseResult> parse_diag(
        const std::vector<uint8_t>& pkt, 
        bool hdlc_encoded = true, 
        bool has_crc = true
    );

    std::unique_ptr<ParseResult> parse_diag_log(const std::vector<uint8_t>& pkt);

    // File processing
    void run_diag();

    // Test function for LTE parser
    void test_lte_parsing(const std::vector<uint8_t>& raw_data);

    // Getters
    DiagLteLogParser* get_lte_parser() const { return lte_parser.get(); }
};

#endif