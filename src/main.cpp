#include <cassert>
#include <fstream>
#include <iostream>
#include <string>
#include "VRAMCache.h"

// Runs automated unit assertions verifying insertion, LRU refresh, eviction, and rejection
void runAutomatedTests() {
    std::cout << "\n--- Running Automated VRAMCache Unit Tests ---\n";
    VRAMCache cache(500);

    // Basic insertion
    cache.loadTexture("tex_A", 200);
    cache.loadTexture("tex_B", 200);
    assert(cache.hasTexture("tex_A") == true);
    assert(cache.hasTexture("tex_B") == true);
    cache.displayCacheStatus();

    // LRU refresh (tex_A becomes MRU, tex_B becomes LRU)
    cache.loadTexture("tex_A", 200);
    cache.displayCacheStatus();

    // Capacity eviction (tex_C needs 200MB -> tex_B must be evicted)
    cache.loadTexture("tex_C", 200);
    assert(cache.hasTexture("tex_A") == true);
    assert(cache.hasTexture("tex_B") == false);
    assert(cache.hasTexture("tex_C") == true);
    cache.displayCacheStatus();

    // Oversized rejection (existing items remain untouched)
    cache.loadTexture("tex_HUGE", 600);
    assert(cache.hasTexture("tex_HUGE") == false);
    assert(cache.hasTexture("tex_A") == true);
    cache.displayCacheStatus();

    std::cout << "All VRAMCache unit tests passed!\n";
}

// Streams texture requests sequentially from an external workload file
void loadFromWorkloadFile(VRAMCache& cache, const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "[ERROR] Could not open workload file: " << filePath << "\n";
        return;
    }

    std::cout << "\n--- Streaming Workload from " << filePath << "---\n";
    std::string texID;
    int sizeMB;
    while (file >> texID >> sizeMB) {
        cache.loadTexture(texID, sizeMB);
        cache.displayCacheStatus();
    }
}

void displayMenu() {
    std::cout << "==========================================\n";
    std::cout << "      VRAM-STREAM TEXTURE SIMULATOR       \n";
    std::cout << "==========================================\n";
    std::cout << "1. Stream a Texture (Manual Input)\n";
    std::cout << "2. Check if Texture is Resident in VRAM\n";
    std::cout << "3. Display Current VRAM Pool Status\n";
    std::cout << "4. Stream Batch File (data/mock_textures.txt)\n";
    std::cout << "5. Run Automated Unit Test Suite\n";
    std::cout << "6. Exit Simulator\n";
    std::cout << "==========================================\n";
    std::cout << "Enter choice (1-6): ";
}

int main() {
    VRAMCache vramPool(500); // Initialize 500 MB simulated GPU VRAM pool
    int choice = 0;

    while (choice != 6) {
        displayMenu();
        if (!(std::cin >> choice)) {
            std::cerr << "Invalid input. Please enter a number (1-6).\n";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }

        if (choice == 1) {
            std::string id;
            int size;
            std::cout << "Enter Texture ID: ";
            std::cin >> id;
            std::cout << "Enter Texture Size (MB): ";
            std::cin >> size;
            vramPool.loadTexture(id, size);
            vramPool.displayCacheStatus();
        } else if (choice == 2) {
            std::string id;
            std::cout << "Enter Texture ID to query: ";
            std::cin >> id;
            std::cout << (vramPool.hasTexture(id)
                ? "[RESULT] '" + id + "' is currently resident in VRAM.\n\n"
                : "[RESULT] '" + id + "' is NOT in VRAM.\n\n");
        } else if (choice == 3) {
            vramPool.displayCacheStatus();
        } else if (choice == 4) {
            loadFromWorkloadFile(vramPool, "data/mock_textures.txt");
        } else if (choice == 5) {
            runAutomatedTests();
        } else if (choice == 6) {
            std::cout << "Shutting down VRAM-Stream Simulator. Memory freed!\n";
        } else {
            std::cout << "Invalid selection. Choose 1-6.\n\n";
        }
    }

    return 0;
}
