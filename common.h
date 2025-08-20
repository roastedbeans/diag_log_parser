#ifndef COMMON_H
#define COMMON_H

#include <vector>
#include <string>
#include <cstdint>
#include <memory>
#include <chrono>

struct QcDiagLogHeader {
    uint8_t cmd_code;
    uint8_t reserved;
    uint16_t length1;
    uint16_t length2;
    uint16_t log_id;
    uint64_t timestamp;
} __attribute__((packed));

struct ParseResult {
    std::vector<std::vector<uint8_t>> cp_packets;
    std::vector<std::vector<uint8_t>> up_packets;
    std::string stdout_msg;
    std::string layer;
    std::chrono::system_clock::time_point timestamp;
    uint8_t radio_id = 0;
};

#endif
