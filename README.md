# LoopRoom

A live collaborative multi-user 4/4 drum step sequencer built in **C++17** (backend + custom binary storage + 12 hand-written data structures/algorithms) and **HTML/CSS/JS + Web Audio API** (frontend).

**Team:**
* Muhammad Daud (`BSCS25010`)
* Abdullah Zulfiqar (`BSCS25118`)

---

## Live Deployment (Two-Tier on Oracle Cloud Always Free)
* **Tier 1 (Frontend VM — Nginx, Port 80):** `http://<TIER1_PUBLIC_IP>` *(update on Day 3)*
* **Tier 2 (Backend VM — C++17 Server, Port 8080):** `http://<TIER2_PUBLIC_IP>:8080` *(update on Day 3)*

---

## Build & Run

### Local Build (Windows / Linux / WSL)
```bash
cmake -S . -B build
cmake --build build
```

Run tests:
```bash
./build/test_ds
./build/test_storage
```

Run Tier 2 server locally:
```bash
./build/looproom_server
# Optional seed flag: ./build/looproom_server --seed
```

Run C++ concurrent load test:
```bash
./build/load_test 127.0.0.1 8080 35
```

### Oracle Cloud (OCI) Two-Tier Deployment
* **Tier 1 VM (Nginx):** Copy `client/` to `/var/www/html`, allow TCP port `80` in OCI VCN Security List + Ubuntu `iptables`.
* **Tier 2 VM (C++ Server):** Build directly on the VM (`cmake -S . -B build && cmake --build build`), allow TCP port `8080` in OCI VCN Security List + Ubuntu `iptables`, and start with:
  ```bash
  ALLOWED_ORIGIN=http://<TIER1_PUBLIC_IP> ./restart.sh
  ```

---

## Data Structures & Algorithms Checklist (12 Items)

| # | Structure / Algorithm | Feature in LoopRoom | Source File |
|---|---|---|---|
| 1 | **2D Array** | 4×16 drum sequencer grid per fixed room | `server/ds/grid2d.hpp` |
| 2 | **Stack** | In-turn Undo & Redo stacks (and iterative DFS) | `server/ds/stack.hpp` |
| 3 | **Circular Queue** | Bounded incoming request queue drained by 1 worker thread (`503` when full) | `server/ds/circular_queue.hpp` |
| 4 | **Min-Heap** | Fair turn scheduler ordered by `(turns_had, join_time)` | `server/ds/min_heap.hpp` |
| 5 | **Hash Table** | Separate chaining + 0.75 rehash for accounts, sessions & duplicate beat hashes | `server/ds/hash_table.hpp` |
| 6 | **DFS** | Connected Block Erase on the drum grid (using our own Stack) | `server/domain/grid_ops.hpp` |
| 7 | **Doubly Linked List** | Saved Beat Version History per room (prev/next stepping) | `server/ds/dlist.hpp` |
| 8 | **BST** | Beat Library search by exact name & prefix | `server/ds/bst.hpp` |
| 9 | **Tree Traversal** | In-order (alphabetical directory) & level-order traversal on BST | `server/ds/bst.hpp` |
| 10 | **Own Sorting (Merge Sort)** | Top Charts (sort by likes desc), newest, and alphabetical | `server/ds/merge_sort.hpp` |
| 11 | **Huffman Coding** | Bit-exact compression/decompression of saved beat grids in `beats.huf` | `server/ds/huffman.hpp` |
| 12 | **BFS** | Pattern Flood-Fill / Spread tool on the 2D drum grid | `server/domain/grid_ops.hpp` |

---

## Binary File Format Specification (`data/`)

All `.bin` files start with a **16-byte header** (`server/storage/file_header.hpp`):
* `magic`: `char[4]` (`"LOOP"`, 4 bytes)
* `version`: `uint32_t` (`1`, 4 bytes)
* `record_count`: `uint32_t` (4 bytes)
* `record_size`: `uint32_t` (4 bytes)

Record `n` starts at byte `16 + n * record_size` (`O(1)` seek). All records are serialized field-by-field with zero struct padding.

### 1. `data/users.bin` (73 bytes / record)
| Field | Type | Size (bytes) | Notes |
|---|---|---|---|
| `user_id` | `uint32_t` | 4 | Sequential user ID |
| `username` | `char[32]` | 32 | Null-padded UTF-8/ASCII |
| `salt` | `char[16]` | 16 | Random per-user salt |
| `pass_hash` | `uint64_t` | 8 | Salted password hash (never plaintext) |
| `is_admin` | `uint8_t` | 1 | `0` = user, `1` = admin |
| `edits_used` | `uint32_t` | 4 | Edits used in current X/Y window |
| `window_start` | `int64_t` | 8 | Unix timestamp of current window |

### 2. `data/rooms.bin` (3 fixed records, 105 bytes / record)
| Field | Type | Size (bytes) | Notes |
|---|---|---|---|
| `room_id` | `uint32_t` | 4 | `0` = Lo-Fi, `1` = Hip-Hop, `2` = Techno |
| `name` | `char[32]` | 32 | Fixed room name |
| `bpm` | `uint32_t` | 4 | Beats per minute |
| `locked` | `uint8_t` | 1 | `1` = room frozen |
| `grid` | `uint8_t[64]` | 64 | Flattened 4×16 drum grid (`0`/`1`) |

### 3. `data/beats.bin` (Metadata + Offset Index into `beats.huf`, 92 bytes / record)
| Field | Type | Size (bytes) | Notes |
|---|---|---|---|
| `beat_id` | `uint32_t` | 4 | Sequential beat ID |
| `room_id` | `uint32_t` | 4 | Source room ID |
| `author_id` | `uint32_t` | 4 | Creator user ID |
| `name` | `char[48]` | 48 | Beat title |
| `likes` | `uint32_t` | 4 | Like counter |
| `pattern_hash` | `uint64_t` | 8 | Hash of 64-byte grid for duplicate check |
| `created_at` | `int64_t` | 8 | Unix timestamp |
| `huf_offset` | `uint64_t` | 8 | Byte offset in `beats.huf` (`O(1)` jump) |
| `huf_length` | `uint32_t` | 4 | Compressed byte length in `beats.huf` |

### 4. `data/beats.huf` (Append-Only Huffman-Compressed Archive)
Variable-length compressed blobs appended in order. Each blob stores the serialized Huffman frequency/code table followed by the bit-packed drum grid. Located in `O(1)` using `(huf_offset, huf_length)` from `beats.bin`.

### 5. `data/events.bin` (Append-Only Event Log, 23 bytes / record — Never Rewritten)
| Field | Type | Size (bytes) | Notes |
|---|---|---|---|
| `event_id` | `uint32_t` | 4 | Sequential event ID |
| `room_id` | `uint32_t` | 4 | Room ID |
| `user_id` | `uint32_t` | 4 | Acting user ID |
| `action` | `uint8_t` | 1 | `0`=Toggle, `1`=Undo, `2`=Redo, `3`=Fill, `4`=Erase, `5`=Save |
| `row` | `uint8_t` | 1 | Grid row (`0–3`) |
| `col` | `uint8_t` | 1 | Grid column (`0–15`) |
| `timestamp` | `int64_t` | 8 | Unix timestamp |

### 6. `data/config.bin` (1 fixed record, 26 bytes — 8 Live Admin Settings)
| Field | Type | Size (bytes) | Default |
|---|---|---|---|
| `max_edits_x` | `uint32_t` | 4 | `20` |
| `reset_window_y` | `uint32_t` | 4 | `60` sec |
| `global_lock` | `uint8_t` | 1 | `0` (unlocked) |
| `turn_duration_sec` | `uint32_t` | 4 | `30` sec |
| `default_bpm` | `uint32_t` | 4 | `120` |
| `max_beats_per_user` | `uint32_t` | 4 | `20` |
| `max_room_users` | `uint32_t` | 4 | `35` |
| `allow_signups` | `uint8_t` | 1 | `1` (enabled) |

---

## HTTP API (Tier 2)
* `GET /api/health` — Server health check
* `POST /api/signup`, `POST /api/login`, `GET /api/me` — Auth & session tokens
* `GET /api/rooms`, `POST /api/rooms/:id/join`, `POST /api/rooms/:id/leave`, `GET /api/rooms/:id/state`
* `POST /api/rooms/:id/toggle`, `undo`, `redo`, `erase` (DFS), `fill` (BFS), `GET /api/rooms/:id/events`
* `POST /api/beats`, `GET /api/beats`, `GET /api/beats/:id`, `POST /api/beats/:id/like`, `GET /api/rooms/:id/versions`
* `GET /api/admin/config`, `PUT /api/admin/config` — Live control panel (admin only)

---


