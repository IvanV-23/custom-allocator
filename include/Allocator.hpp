#pragma once
#include <cstddef> 
#include <iostream>

class LinearAllocator {
public:
    // 1. Constructor
    LinearAllocator(size_t totalSize);

    // 2. Destructor: Gives the memory back to the OS when we are done
    ~LinearAllocator();


    void* allocate(size_t size, size_t alignment);

    
    void reset();

    
    LinearAllocator(const LinearAllocator&) = delete;
    LinearAllocator& operator=(const LinearAllocator&) = delete;

private:
    size_t m_totalSize;    // How big is our "pool"?
    size_t m_usedMemory;   // How much have we handed out so far?
    std::byte* m_startPtr; // The very first byte of our big block
    std::byte* m_offsetPtr;// The next available spot to give away
};
