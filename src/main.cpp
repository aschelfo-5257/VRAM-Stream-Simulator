#include <cassert>
#include <iostream>
#include "VRAMCache.h"

int main() {
    VRAMCache cache(500);

    // Test basic insertion
    cache.loadTexture("tex_A", 200);
    cache.loadTexture("tex_B", 200);
    assert(cache.hasTexture("tex_A") == true);
    assert(cache.hasTexture("tex_B") == true);

    // Test LRU refresh (tex_A becomes MRU, tex_B becomes LRU)
    cache.loadTexture("tex_A", 200);

    // Test capacity eviction (tex_C needs 200MB -> tex_B must be evicted)
    cache.loadTexture("tex_C", 200);
    assert(cache.hasTexture("tex_A") == true);
    assert(cache.hasTexture("tex_B") == false);
    assert(cache.hasTexture("tex_C") == true);

    // Test oversized rejection (existing items remain untouched)
    cache.loadTexture("tex_HUGE", 600);
    assert(cache.hasTexture("tex_HUGE") == false);
    assert(cache.hasTexture("tex_A") == true);

    std::cout << "All VRAMCache unit tests passed!\n";
    return 0;
}
