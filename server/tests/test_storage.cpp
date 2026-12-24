#include "storage/file_header.hpp"
#include "domain/models.hpp"

#include <cassert>
#include <iostream>
#include <sstream>

using namespace std;
using namespace looproom;

void test_header_read_write() {
    // Use an in-memory binary stream to test writing and reading the 16-byte header
    stringstream fakeFile(ios::in | ios::out | ios::binary);

    FileHeader saved;
    saved.record_count = 42;
    saved.record_size = BEAT_RECORD_SIZE;
    assert(write_file_header(fakeFile, saved));

    FileHeader loaded;
    assert(read_file_header(fakeFile, loaded));
    assert(validate_file_header(loaded, BEAT_RECORD_SIZE));
    assert(loaded.record_count == 42);

    // Check O(1) record offset math: header (16) + n * record_size
    assert(record_offset(0, BEAT_RECORD_SIZE) == 16);
    assert(record_offset(5, BEAT_RECORD_SIZE) == 16 + 5 * BEAT_RECORD_SIZE);

    // Corrupted magic bytes must be rejected
    loaded.magic[0] = 'X';
    assert(!validate_file_header(loaded, BEAT_RECORD_SIZE));
}

int main() {
    cout << "[test_storage] Running LoopRoom storage tests...\n";
    test_header_read_write();
    cout << "[test_storage] All active tests passed!\n";
    return 0;
}
