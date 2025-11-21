#ifndef VECTORMEMORYRESOURCE_H
#define VECTORMEMORYRESOURCE_H

#include <memory_resource>
#include <vector>
#include <stdexcept>

class VectorMemoryResource : public std::pmr::memory_resource {
private:
    struct Block {
        void* ptr;
        size_t size;
        bool used;
        
        Block(void* p, size_t s, bool u = false) : ptr(p), size(s), used(u) {}
    };
    
    std::vector<Block> blocks;
    
public:
    VectorMemoryResource() = default;
    ~VectorMemoryResource();
    
    VectorMemoryResource(const VectorMemoryResource&) = delete;
    VectorMemoryResource& operator=(const VectorMemoryResource&) = delete;
    
    size_t get_used_memory() const;
    size_t get_block_count() const;

protected:
    void* do_allocate(size_t bytes, size_t alignment) override;
    void do_deallocate(void* ptr, size_t bytes, size_t alignment) override;
    bool do_is_equal(const memory_resource& other) const noexcept override;
};

#endif