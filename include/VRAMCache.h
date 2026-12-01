#ifndef VRAMCACHE_H
#define VRAMCACHE_H

#include <string>
#include <unordered_map>
#include "TextureNode.h"

/**
 * @class VRAMCache
 * @brief Simulates a game engine's Video RAM (VRAM) texture pool using an
 *        O(1) Least Recently Used (LRU) cache backed by a doubly linked list
 *        and hash map
 */

class VRAMCache {
private:
    int maxCapacityMB; // Maximum physical VRAM limit in MB
    int currentUsedMB; // Active VRAM currently allocated in MB
    TextureNode* head; // Dummy head (Most Recently Used side)
    TextureNode* tail; // Dummy tail (Least Recently Used side)
    std::unordered_map<std::string, TextureNode*> cacheMap; // O(1) lookup table mapping textureID -> node

    // Internal O(1) doubly linked list pointer helpers
    void addToFront(TextureNode* node);
    void removeNode(TextureNode* node);
    void moveToFront(TextureNode* node);
    void evictLRU();

public:
    VRAMCache(int capacityMB);
    ~VRAMCache();

    // Core VRAM streaming and diagnostic operations
    void loadTexture(const std::string& textureID, int sizeMB);
    bool hasTexture(const std::string& textureID) const;
    void displayCacheStatus() const;
};

#endif
