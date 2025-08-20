#ifndef HDLC_H
#define HDLC_H

#include <vector>
#include <cstdint>

class HDLCDecoder {
private:
    static const uint8_t HDLC_FLAG = 0x7E;
    static const uint8_t HDLC_ESCAPE = 0x7D;
    static const uint8_t HDLC_ESCAPE_XOR = 0x20;

public:
    std::vector<uint8_t> unwrap(const std::vector<char>& input);
};

#endif