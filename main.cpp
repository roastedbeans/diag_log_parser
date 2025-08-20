#include "qualcomm_parser.h"
#include "fileio.h"
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Usage: " << argv[0] << " <input_file> [options]" << std::endl;
        std::cout << "Options:" << std::endl;
        std::cout << "  --test-lte    Test LTE parsing with sample data" << std::endl;
        std::cout << "  --help        Show this help message" << std::endl;
        return 1;
    }

    std::string input_file;
    bool test_lte = false;

    // Parse command line options
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "--test-lte") {
            test_lte = true;
        } else if (arg == "--help") {
            std::cout << "Usage: " << argv[0] << " <input_file> [options]" << std::endl;
            std::cout << "Options:" << std::endl;
            std::cout << "  --test-lte    Test LTE parsing with sample data" << std::endl;
            std::cout << "  --help        Show this help message" << std::endl;
            return 0;
        } else if (arg[0] != '-') {
            // First non-option argument is the input file
            if (input_file.empty()) {
                input_file = arg;
            }
        }
    }

    if (test_lte) {
        std::cout << "=== Testing LTE Parser ===" << std::endl;
        
        // Create sample LTE data for testing
        std::vector<uint8_t> test_data = {
            0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // DIAG_LOG_F header
            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // timestamp
            0x00, 0xB0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // LTE log ID
            0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00   // sample LTE data
        };

        QualcommParser parser;
        parser.test_lte_parsing(test_data);
        return 0;
    }

    std::cout << "Processing file: " << input_file << std::endl;

    // Create FileIO instance
    std::vector<std::string> files = {input_file};
    FileIO io(files);

    if (!io.is_file_available()) {
        std::cerr << "Error: Could not open file " << input_file << std::endl;
        return 1;
    }

    // Create QualcommParser and set IO device
    QualcommParser parser;
    parser.set_io_device(&io);

    // Run the parser
    std::cout << "Starting Qualcomm diagnostic log parsing..." << std::endl;
    parser.run_diag();

    std::cout << "Parsing completed." << std::endl;
    return 0;
}
