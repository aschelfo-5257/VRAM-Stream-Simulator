#ifndef TEXTURENODE_H
#define TEXTURENODE_H

#include <string>

/**
 * @class TextureNode
 * @brief Represents a single game texture asset stored inside the VRAM pool
 *        Forms a node within a doubly linked list ordered by access recency.
 */

class TextureNode {
public:
    std::string textureID; // Unique identifier for the texture asset
    int sizeMB;            // Memory footprint of the texture in megabytes
    TextureNode* prev;     // Pointer to the more recently used neighbor
    TextureNode* next;     // Pointer to the less recently used neighbor

    // Constructor initializes texture metadata and sets neighbor pointers to nullptr
    TextureNode(std::string id, int size, TextureNode* prevNode = nullptr, TextureNode* nextNode = nullptr)
        : textureID(id), sizeMB(size), prev(prevNode), next(nextNode) {}
};

#endif
