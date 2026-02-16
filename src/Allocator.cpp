#include "Allocator.hpp"
#include <cstdlib> // For malloc and free
#include <memory>  // For std::align

// 1. Constructor: Ask the OS for a big slab of bytes
LinearAllocator::LinearAllocator(size_t totalSize) 
    : m_totalSize(totalSize), m_usedMemory(0) {
    
    // We use malloc to get a block of raw memory
    m_startPtr = static_cast<std::byte*>(std::malloc(totalSize));
    m_offsetPtr = m_startPtr;
}

// 2. Destructor: Give it all back
LinearAllocator::~LinearAllocator() {
    std::free(m_startPtr);
    m_startPtr = nullptr;
}

// 3. The Allocate Function: The "Math" part
void* LinearAllocator::allocate(size_t size, size_t alignment) {
    // Determine how much space we need to skip to satisfy alignment
    // Example: If offset is 3 and alignment is 4, we need to skip 1 byte.
    
    // std::align is a magic helper function that:
    // 1. Checks if m_offsetPtr is aligned.
    // 2. If not, it moves the pointer forward to the next aligned address.
    // 3. It subtracts the "wasted" bytes from our remaining space.
    
    void* ptr = static_cast<void*>(m_offsetPtr);
    size_t space = m_totalSize - m_usedMemory;

    if (std::align(alignment, size, ptr, space)) {
        // Now 'ptr' is aligned and 'space' is updated.
        // Check if we actually have enough room left for the data.
        if (m_usedMemory + size <= m_totalSize) {
            
            // Move our internal "offset" forward by the size requested
            // We use reinterpret_cast because you can't do math on void*
            std::byte* alignedPtr = static_cast<std::byte*>(ptr);
            m_offsetPtr = alignedPtr + size;
            
            // Update how much total memory we've used (including alignment padding)
            m_usedMemory = m_totalSize - space + size;
            
            return ptr;
        }
    }

    // If we reach here, we are out of memory!
    return nullptr; 
}

// 4. Reset: Just move the "marker" back to the start
void LinearAllocator::reset() {
    m_offsetPtr = m_startPtr;
    m_usedMemory = 0;
}