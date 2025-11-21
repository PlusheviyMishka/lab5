#include "../include/VectorMemoryResource.h"
#include <iostream>

VectorMemoryResource::~VectorMemoryResource() {
    for (auto& block : blocks) {
        if (block.ptr) {
            ::operator delete(block.ptr);
        }
    }
    blocks.clear();
}

size_t VectorMemoryResource::get_used_memory() const {
    size_t total = 0;
    for (const auto& block : blocks) {
        if (block.used) {
            total += block.size;
        }
    }
    return total;
}

size_t VectorMemoryResource::get_block_count() const {
    return blocks.size();
}

void* VectorMemoryResource::do_allocate(size_t bytes, size_t alignment) {
    for (auto& block : blocks) {
        if (!block.used && block.size >= bytes) {
            block.used = true;
            return block.ptr;
        }
    }
    
    void* new_ptr = ::operator new(bytes);
    blocks.emplace_back(new_ptr, bytes, true);
    return new_ptr;
}

void VectorMemoryResource::do_deallocate(void* ptr, size_t bytes, size_t alignment) {
    for (auto& block : blocks) {
        if (block.ptr == ptr && block.used) {
            block.used = false;
            return;
        }
    }
    throw std::runtime_error("Attempt to deallocate unknown block");
}

bool VectorMemoryResource::do_is_equal(const memory_resource& other) const noexcept {
    return this == &other;
}