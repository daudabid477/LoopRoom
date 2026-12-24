#pragma once

#include <cstdint>
#include <cstring>
#include <fstream>
#include <string>

namespace looproom {

const char FILE_MAGIC[4] = {'L', 'O', 'O', 'P'};
const uint32_t FORMAT_VERSION = 1;
const uint32_t FILE_HEADER_SIZE = 16; // 4 + 4 + 4 + 4 bytes

// Every .bin file starts with these 16 bytes so we can verify the file isn't corrupted.
struct FileHeader {
    char magic[4] = {'L', 'O', 'O', 'P'};
    uint32_t version = FORMAT_VERSION;
    uint32_t record_count = 0;
    uint32_t record_size = 0;
};

// Write the 16-byte header at byte 0 of a binary file (field by field, no struct padding)
inline bool write_file_header(std::ostream& out, const FileHeader& header) {
    out.seekp(0, std::ios::beg);
    out.write(header.magic, 4);
    out.write((const char*)&header.version, 4);
    out.write((const char*)&header.record_count, 4);
    out.write((const char*)&header.record_size, 4);
    return out.good();
}

// Read the 16-byte header from byte 0 of a binary file
inline bool read_file_header(std::istream& in, FileHeader& header) {
    in.seekg(0, std::ios::beg);
    in.read(header.magic, 4);
    in.read((char*)&header.version, 4);
    in.read((char*)&header.record_count, 4);
    in.read((char*)&header.record_size, 4);
    return in.good();
}

// Check that the magic letters ("LOOP"), version, and record size match what we expect
inline bool validate_file_header(const FileHeader& header, uint32_t expected_record_size) {
    bool magic_ok = (std::memcmp(header.magic, FILE_MAGIC, 4) == 0);
    bool version_ok = (header.version == FORMAT_VERSION);
    bool size_ok = (header.record_size == expected_record_size);
    return magic_ok && version_ok && size_ok;
}

// Formula from the rubric: record n starts at byte (16 + n * record_size) for O(1) seek
inline long long record_offset(uint32_t index, uint32_t record_size) {
    return (long long)FILE_HEADER_SIZE + (long long)index * (long long)record_size;
}

// Copy a normal C++ string into a fixed-size char array (e.g., char username[32])
inline void copy_fixed_str(char* dest, size_t dest_size, const std::string& text) {
    std::memset(dest, 0, dest_size);
    size_t len = text.size();
    if (len >= dest_size) {
        len = dest_size - 1; // leave 1 byte for '\0'
    }
    std::memcpy(dest, text.c_str(), len);
}

// Convert a fixed-size char array back into a normal C++ string
inline std::string read_fixed_str(const char* src, size_t src_size) {
    size_t len = 0;
    while (len < src_size && src[len] != '\0') {
        len++;
    }
    return std::string(src, len);
}

} // namespace looproom
