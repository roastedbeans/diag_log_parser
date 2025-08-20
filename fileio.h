#ifndef FILEIO_H
#define FILEIO_H

#include <vector>
#include <string>
#include <fstream>

class FileIO {
private:
   std::vector<std::string> fnames;
   std::string fname;
   bool file_available;
   std::ifstream* f;
   bool block_until_data;

   void _open_file(const std::string& fname);

public:
   FileIO(std::vector<std::string> fnames);
   ~FileIO();

   std::vector<char> read(size_t read_size, bool decode_hdlc = false);
   void open_next_file();
   void write(const std::vector<char>& write_buf, bool encode_hdlc = false);
   void write_then_read_discard(const std::vector<char>& write_buf, size_t read_size, bool encode_hdlc = false);
   
   bool is_file_available() const;
   std::string get_current_filename() const;
};

#endif
