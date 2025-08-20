#include "hdlc.h"
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <stdexcept>
#include <iostream>
#include <cstdio>

#ifdef HAVE_ZLIB
#include <zlib.h>
#endif

#ifdef HAVE_BZIP2
#include <bzlib.h>
#endif

#include "fileio.h"
#include "hdlc.h"
#include <algorithm>
#include <stdexcept>

FileIO::FileIO(std::vector<std::string> fnames) 
    : fnames(fnames), fname(""), file_available(true), f(nullptr), block_until_data(false) {
    std::reverse(this->fnames.begin(), this->fnames.end());
    open_next_file();
}

FileIO::~FileIO() {
    if (f) {
        f->close();
        delete f;
    }
}

void FileIO::_open_file(const std::string& fname) {
    if (f) {
        f->close();
        delete f;
        f = nullptr;
    }

    if (fname.find(".gz") != std::string::npos) {
#ifdef HAVE_ZLIB
        // Would need custom gzip wrapper or use external library
        throw std::runtime_error("Gzip support not implemented");
#else
        throw std::runtime_error("Gzip support not available");
#endif
    } else if (fname.find(".bz2") != std::string::npos) {
#ifdef HAVE_BZIP2
        // Would need custom bzip2 wrapper or use external library
        throw std::runtime_error("Bzip2 support not implemented");
#else
        throw std::runtime_error("Bzip2 support not available");
#endif
    } else {
        f = new std::ifstream(fname, std::ios::binary);
    }
}

std::vector<char> FileIO::read(size_t read_size, bool decode_hdlc) {
    std::vector<char> buf(read_size);
    try {
        if (f && f->is_open()) {
            f->read(buf.data(), read_size);
            size_t bytes_read = f->gcount();
            buf.resize(bytes_read);
        }
    } catch (...) {
        return std::vector<char>();
    }
    
    if (decode_hdlc) {
         HDLCDecoder decoder;
         auto unwrapped = decoder.unwrap(buf);
         buf.assign(unwrapped.begin(), unwrapped.end());
     }
    return buf;
}

void FileIO::open_next_file() {
    try {
        if (fnames.empty()) {
            file_available = false;
            return;
        }
        fname = fnames.back();
        fnames.pop_back();
    } catch (const std::exception&) {
        file_available = false;
        return;
    }
    _open_file(fname);
}

void FileIO::write(const std::vector<char>& write_buf, bool encode_hdlc) {
    // Empty implementation like Python version
    (void)write_buf;  // Suppress unused parameter warning
    (void)encode_hdlc; // Suppress unused parameter warning
}

void FileIO::write_then_read_discard(const std::vector<char>& write_buf, size_t read_size, bool encode_hdlc) {
    write(write_buf);
    read(read_size);
    (void)encode_hdlc; // Suppress unused parameter warning
}

bool FileIO::is_file_available() const { 
    return file_available; 
}

std::string FileIO::get_current_filename() const { 
    return fname; 
}

// Main function removed - now in main.cpp