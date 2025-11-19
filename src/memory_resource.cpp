#include "memory_resource.hpp"

namespace mem_res {

MemoryResource::~MemoryResource() {
    for (void* ptr : alloc_blocks_) {
        ::operator delete(ptr);
    }
}

void* MemoryResource::do_allocate(size_t bytes, size_t alignment) {
    for (auto it = mem_blocks_.begin(); it != mem_blocks_.end(); ++it) {
        if (it->sz >= bytes) {
            void* ptr = it->ptr;
            mem_blocks_.erase(it);
            return ptr;
        }
    }
    void* ptr = ::operator new(bytes);
    alloc_blocks_.push_back(ptr);
    return ptr;
}

void MemoryResource::do_deallocate(void* ptr, size_t bytes, size_t alignment) {
    mem_blocks_.push_back({ptr, bytes});
}

bool MemoryResource::do_is_equal(const std::pmr::memory_resource& other) const noexcept {
    return this == &other;
}


} // namespace mem_res