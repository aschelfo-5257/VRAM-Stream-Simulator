#ifndef TEXTURENODE_H
#define TEXTURENODE_H

#include <string>

class TextureNode {
public:
    std::string textureID;
    int sizeMB;
    TextureNode* prev;
    TextureNode* next;

    TextureNode(std::string id, int size, TextureNode* prevNode = nullptr, TextureNode* nextNode = nullptr)
        : textureID(id), sizeMB(size), prev(prevNode), next(nextNode) {}
};

#endif
