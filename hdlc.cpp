#include "hdlc.h"

std::vector<uint8_t> HDLCDecoder::unwrap(const std::vector<char>& input) {
    std::vector<uint8_t> output;
    bool escaped = false;
    
    for (size_t i = 0; i < input.size(); i++) {
        uint8_t byte = static_cast<uint8_t>(input[i]);
        
        if (byte == HDLC_FLAG) {
            continue;
        }
        
        if (byte == HDLC_ESCAPE && !escaped) {
            escaped = true;
            continue;
        }
        
        if (escaped) {
            byte ^= HDLC_ESCAPE_XOR;
            escaped = false;
        }
        
        output.push_back(byte);
    }
    
    return output;
}