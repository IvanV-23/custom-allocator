#include <iostream>
#include "Allocator.hpp"

struct Player {
    int id;
    float health;
};

int main() {
    // Create an allocator with 1KB of memory
    LinearAllocator arena(1024);

    // Allocate space for a Player
    void* mem = arena.allocate(sizeof(Player), alignof(Player));

    if (mem != nullptr) {
        // Use "Placement New" to construct a Player in that specific memory
        Player* myPlayer = new (mem) Player{1, 100.0f};
        
        std::cout << "Player ID: " << myPlayer->id << " at address: " << mem << std::endl;
    }

    return 0;
}