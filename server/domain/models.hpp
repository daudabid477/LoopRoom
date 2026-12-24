#pragma once

#include <array>
#include <cstdint>

namespace looproom {

// Grid & Fixed Room Constants
constexpr int GRID_ROWS = 4;   // 0: Kick, 1: Snare, 2: Hi-Hat, 3: Clap
constexpr int GRID_COLS = 16;  // 16 steps (one 4/4 bar)
constexpr int GRID_CELLS = GRID_ROWS * GRID_COLS; // 64 bytes
constexpr int NUM_FIXED_ROOMS = 3; // 0: Lo-Fi, 1: Hip-Hop, 2: Techno

// Exact serialized byte sizes (field-by-field, zero struct padding)
constexpr uint32_t USER_RECORD_SIZE = 73;
constexpr uint32_t ROOM_RECORD_SIZE = 105;
constexpr uint32_t BEAT_RECORD_SIZE = 92;
constexpr uint32_t EVENT_RECORD_SIZE = 23;
constexpr uint32_t CONFIG_RECORD_SIZE = 26;

enum class EventAction : uint8_t {
    Toggle = 0,
    Undo = 1,
    Redo = 2,
    FloodFill = 3,
    BlockErase = 4,
    SaveBeat = 5
};

// Stored in data/users.bin (73 bytes/record)
struct UserRecord {
    uint32_t user_id = 0;       // 4B
    char username[32] = {};     // 32B
    char salt[16] = {};         // 16B
    uint64_t pass_hash = 0;     // 8B
    uint8_t is_admin = 0;       // 1B
    uint32_t edits_used = 0;    // 4B
    int64_t window_start = 0;   // 8B (Unix timestamp)
};

// Stored in data/rooms.bin (3 fixed records, 105 bytes/record)
struct RoomRecord {
    uint32_t room_id = 0;                      // 4B
    char name[32] = {};                        // 32B
    uint32_t bpm = 120;                        // 4B
    uint8_t locked = 0;                        // 1B
    std::array<uint8_t, GRID_CELLS> grid = {}; // 64B (0 = off, 1 = on)
};

// Stored in data/beats.bin (92 bytes/record — acts as metadata + offset index into beats.huf)
struct BeatRecord {
    uint32_t beat_id = 0;       // 4B
    uint32_t room_id = 0;       // 4B
    uint32_t author_id = 0;     // 4B
    char name[48] = {};         // 48B
    uint32_t likes = 0;         // 4B
    uint64_t pattern_hash = 0;  // 8B (duplicate pattern check)
    int64_t created_at = 0;     // 8B (Unix timestamp)
    uint64_t huf_offset = 0;    // 8B (byte offset into beats.huf)
    uint32_t huf_length = 0;    // 4B (compressed byte length in beats.huf)
};

// Stored in data/events.bin (append-only log, 23 bytes/record)
struct EventRecord {
    uint32_t event_id = 0;      // 4B
    uint32_t room_id = 0;       // 4B
    uint32_t user_id = 0;       // 4B
    uint8_t action = 0;         // 1B (EventAction)
    uint8_t row = 0;            // 1B
    uint8_t col = 0;            // 1B
    int64_t timestamp = 0;      // 8B (Unix timestamp)
};

// Stored in data/config.bin (1 fixed record, 26 bytes — 8 live admin settings)
struct ConfigRecord {
    uint32_t max_edits_x = 20;        // 4B (X limit per account)
    uint32_t reset_window_y = 60;     // 4B (Y reset window in seconds)
    uint8_t global_lock = 0;          // 1B (1 = read-only moderation freeze)
    uint32_t turn_duration_sec = 30;  // 4B
    uint32_t default_bpm = 120;       // 4B
    uint32_t max_beats_per_user = 20; // 4B
    uint32_t max_room_users = 35;     // 4B
    uint8_t allow_signups = 1;        // 1B
};

} // namespace looproom
