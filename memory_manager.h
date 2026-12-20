
#ifndef MEMORY_MANAGER_H
#define MEMORY_MANAGER_H

#include <vector>
#include <string>

using namespace std;

struct MemoryBlock {
    int id;
    int size;
    bool allocated;
};

class MemoryManager {
private:
    vector<MemoryBlock> blocks;

    int nextId;
    int totalMemory;
    int usedMemory;

public:
    MemoryManager();

    void allocateMemory(int size);
    void deallocateMemory(int id);
    void displayMemory();
};

#endif
