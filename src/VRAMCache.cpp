#include "VRAMCache.h"
#include <iostream>

VRAMCache::VRAMCache(int capacityMB) 
    : maxCapacityMB(capacityMB), currentUsedMB(0) {
    head = new TextureNode("HEAD", 0);
    tail = new TextureNode("TAIL", 0);
    head->next = tail;
    tail->prev = head;    
}

VRAMCache::~VRAMCache() {
    TextureNode* current = head;
    while (current != nullptr) {
        TextureNode* nextNode = current->next;
        delete current;
        current = nextNode;
    }
}

void VRAMCache::addToFront(TextureNode* node) {
    node->next = head->next;
    node->prev = head;
    head->next->prev = node;
    head->next = node;
}

void VRAMCache::removeNode(TextureNode* node) {
    node->prev->next = node->next;
    node->next->prev = node->prev;
}

void VRAMCache::moveToFront(TextureNode* node) {
    removeNode(node);
    addToFront(node);
}

void VRAMCache::evictLRU() {
    if (tail->prev == head) return;

    TextureNode* lruNode = tail->prev;
    removeNode(lruNode);
    cacheMap.erase(lruNode->textureID);
    currentUsedMB -= lruNode->sizeMB;
    delete lruNode;
}

void VRAMCache::loadTexture(const std::string& textureID, int sizeMB) {
    if (sizeMB > maxCapacityMB) {
        std::cout << "Error: Texture exceeds total VRAM capacity.\n";
        return;
    }

    // Cache Hit
    if (cacheMap.find(textureID) != cacheMap.end()) {
        TextureNode* existing = cacheMap[textureID];
        moveToFront(existing);
        return;
    }

    // Cache Miss: Evict until enough space is available
    while (currentUsedMB + sizeMB > maxCapacityMB) {
        evictLRU();
    }

    TextureNode* newNode = new TextureNode(textureID, sizeMB);
    addToFront(newNode);
    cacheMap[textureID] = newNode;
    currentUsedMB += sizeMB;
}

bool VRAMCache::hasTexture(const std::string& textureID) const {
    return cacheMap.find(textureID) != cacheMap.end();
}

void VRAMCache::displayCacheStatus() const {
    std::cout << "VRAM Used: " << currentUsedMB << "/" << maxCapacityMB << " MB | MRU -> ";
    TextureNode* curr = head->next;
    while (curr != tail) {
        std::cout << "[" << curr->textureID << " (" << curr->sizeMB << "MB)] ";
        curr = curr->next;
    }
    std::cout << "<- LRU\n";
}
