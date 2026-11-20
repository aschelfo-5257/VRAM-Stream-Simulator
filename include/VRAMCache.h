#ifndef VRAMCACHE_H
#define VRAMCACHE_H

#include <string>
#include <unordered_map>
#include "TextureNode.h"

class VRAMCache {
private:
    int maxCapacityMB;
    int currentUsedMB;
    TextureNode* head; // Dummy head (Most Recently Used side)
    TextureNode* tail; // Dummy tail (Least Recently Used side)
    std::unordered_map<std::string, TextureNode*> cacheMap;

    void addToFront(TextureNode* node);
    void removeNode(TextureNode* node);
    void moveToFront(TextureNode* node);
    void evictLRU();

public:
    VRAMCache(int capacityMB);
    ~VRAMCache();

    void loadTexture(const std::string& textureID, int sizeMB);
    bool hasTexture(const std::string& textureID) const;
    void displayCacheStatus() const;
};

#endif
