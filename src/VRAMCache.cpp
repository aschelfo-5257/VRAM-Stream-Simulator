#include "VRAMCache.h"
#include <iostream>

// Initializes dummy sentinel nodes (HEAD <-> TAIL) for O(1) boundary-safe list operations
VRAMCache::VRAMCache(int capacityMB) 
    : maxCapacityMB(capacityMB), currentUsedMB(0) {
    head = new TextureNode("HEAD", 0);
    tail = new TextureNode("TAIL", 0);
    head->next = tail;
    tail->prev = head;    
}

// Frees all dynamically allocated TextureNode instances, including sentinels
VRAMCache::~VRAMCache() {
    TextureNode* current = head;
    while (current != nullptr) {
        TextureNode* nextNode = current->next;
        delete current;
        current = nextNode;
    }
}

// Inserts a node immediately after dummy head (Most Recently Used position) in O(1) time
void VRAMCache::addToFront(TextureNode* node) {
    node->next = head->next;
    node->prev = head;
    head->next->prev = node;
    head->next = node;
}

// Unlinks an existing node from its current doubly linked list position in O(1) time
void VRAMCache::removeNode(TextureNode* node) {
    node->prev->next = node->next;
    node->next->prev = node->prev;
}

// Promotes an accessed node to the Most Recently Used (front) position in O(1) time
void VRAMCache::moveToFront(TextureNode* node) {
    removeNode(node);
    addToFront(node);
}

// Removes and deallocates the Least Recently Used node (immediately before dummy tail)
void VRAMCache::evictLRU() {
    if (tail->prev == head) return;

    TextureNode* lruNode = tail->prev;
    removeNode(lruNode);
    cacheMap.erase(lruNode->textureID);
    currentUsedMB -= lruNode->sizeMB;
    delete lruNode;
}

// Streams a texture into VRAM: promotes on hit, evicts LRU entries on miss if full
void VRAMCache::loadTexture(const std::string& textureID, int sizeMB) {
    if (sizeMB <= 0) {
        std::cerr << "[ERROR] Invalid texture size for '" << textureID << "'.\n";
        return;
    }

    if (sizeMB > maxCapacityMB) {
        std::cerr << "[ERROR] Texture '" << textureID << "' (" << sizeMB
                  << " MB) exceeds total VRAM capacity (" << maxCapacityMB << " MB).\n";
        return;
    }
    
    // Cache Hit: O(1) lookup via hash map, promote node to MRU head
    if (cacheMap.find(textureID) != cacheMap.end()) {
        std::cout << "[HIT] Texture '" << textureID << "' found in VRAM. Promoting to MRU.\n";
        TextureNode* existing = cacheMap[textureID];
        moveToFront(existing);
        return;
    }

    // Cache Miss: Evict least recently used textures until enough VRAM is available
    std::cout << "[MISS] Streaming '" << textureID << "' (" << sizeMB << " MB) into VRAM...\n";
    while (currentUsedMB + sizeMB > maxCapacityMB) {
        evictLRU();
    }

    TextureNode* newNode = new TextureNode(textureID, sizeMB);
    addToFront(newNode);
    cacheMap[textureID] = newNode;
    currentUsedMB += sizeMB;
}

// Returns true if the requested texture is currently resident in VRAM (O(1) average)
bool VRAMCache::hasTexture(const std::string& textureID) const {
    return cacheMap.find(textureID) != cacheMap.end();
}

// Prints current memory utilization and linked-list order from MRU to LRU
void VRAMCache::displayCacheStatus() const {
    std::cout << "VRAM Used: " << currentUsedMB << " / " << maxCapacityMB << " MB | MRU -> ";
    TextureNode* curr = head->next;
    while (curr != tail) {
        std::cout << "[" << curr->textureID << " (" << curr->sizeMB << " MB)] -> ";
        curr = curr->next;
    }
    std::cout << "LRU\n\n";
}
