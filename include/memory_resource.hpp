#pragma once

#include <iostream>
#include <list>
#include <memory_resource>

namespace mem_res {

class MemoryResource : public std::pmr::memory_resource {
public:
    MemoryResource() = default;

    ~MemoryResource() override;

    MemoryResource(const MemoryResource&) = delete;

    MemoryResource& operator=(const MemoryResource&) = delete;

    MemoryResource(MemoryResource&&) = delete;

    MemoryResource& operator=(MemoryResource&&) = delete;

protected:
    void* do_allocate(size_t bytes, size_t alignment) override;

    void do_deallocate(void* ptr, size_t bytes, size_t alignment) override;

    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;
    
private:
    struct MemBlock {
        void* ptr;
        size_t sz;
    };

    std::list<void*> alloc_blocks_;
    std::list<MemBlock> mem_blocks_;
};

} // namespace mem_res 