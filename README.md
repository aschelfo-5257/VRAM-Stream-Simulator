# VRAM-Stream-Simulator---Final-Project-Data-Structures-

## Project Overview
**VRAM-Stream-Simulator** is a command-line C++17 simulation utility designed to model how a modern game engine manages its Video RAM (VRAM) texture pool. By synchronizing a custom **Doubly Linked List** with a **Hash Map** (`std::unordered_map`), the application achieves **O(1)** time complexity for texture lookups, recency updates, and Least Recently Used (LRU) memory evictions when VRAM capacity limits are reached.

---

## Code Architecture & Data Structures :clipboard:
* **`TextureNode` (`include/TextureNode.h`):** Represents an individual game asset in VRAM, storing the texture identifier (`string`), memory footprint in megabytes (`int`/`size_t`), and bidirectional `prev` and `next` pointers.
* **`VRAMCache` (`include/VRAMCache.h`, `src/VRAMCache.cpp`):** Manages the active VRAM pool using a doubly linked list ordered from Most Recently Used (head) to Least Recently Used (tail), paired with an `std::unordered_map<std::string, TextureNode*>` for instant O(1) node access.
* **Driver & Test Suite (`src/main.cpp`):** Initializes the VRAM capacity boundary, processes texture streaming requests, and executes boundary/stress tests.

---

## Application Inputs and Outputs :paperclips:

### Expected Inputs
* **VRAM Capacity Configuration:** Maximum memory pool size in megabytes (MB) defined at cache initialization (e.g., `500 MB`).
* **Texture Stream Requests:** Asset requests containing a unique texture ID (e.g., `"tex_A"`) and memory size in MB, supplied either programmatically via test scenarios, interactive console prompts, or batch-loaded from `data/mock_textures.txt`.

### Expected Outputs
* **Cache Hit / Miss Logs:** Real-time console status messages indicating whether a requested texture was found in VRAM (`HIT` - promoted to MRU head) or loaded from disk (`MISS` - inserted into VRAM).
* **Eviction & Memory Alerts:** Console notifications whenever one or more least recently used textures are evicted from the tail of the list to free space for incoming assets.
* **VRAM Pool State Visualization:** Formatted console readout displaying current memory usage (`Used MB / Max MB`) and the active texture recency order (`MRU -> ... -> LRU`).
* **Boundary Error Handling (`std::cerr`):** Diagnostic error messages printed to standard error when a requested texture exceeds the total physical VRAM capacity, rejecting the oversized asset without corrupting existing cached entries.

---

## Repository Structure :pencil:
```
VRAM-Stream-Simulator/
├── data/
│   ├── CMakeLists.txt         # C++17 CMake build configuration
│   └── mock_textures.txt      # Sample texture streaming workload data
├── docs/
│   └── architecture.drawio    # System flowchart and architecture diagrams
├── include/
│   ├── TextureNode.h          # Doubly linked list node structure
│   └── VRAMCache.h            # LRU VRAM cache class declaration
├── src/
│   ├── VRAMCache.cpp          # O(1) lookup, pointer re-linking, and eviction logic
│   └── main.cpp               # Application entry point and simulation scenarios
├── LICENSE
└── README.md

```
