
#include "memory_manager.h"
#include <iostream>
#include <iomanip>

using namespace std;

MemoryManager::MemoryManager() {
    nextId = 1;
    totalMemory = 1024;
    usedMemory = 0;
}

void MemoryManager::allocateMemory(int size) {

    if (size <= 0) {
        cout << "\nInvalid memory size!\n";
        return;
    }

    if (size > totalMemory - usedMemory) {
        cout << "\nMemory allocation failed!";
        cout << "\nInsufficient available memory.\n";
        cout << "Available Memory: "
             << totalMemory - usedMemory << " KB\n";
        return;
    }

    MemoryBlock block;

    block.id = nextId++;
    block.size = size;
    block.allocated = true;

    blocks.push_back(block);
    usedMemory += size;

    cout << "\nMemory allocated successfully!";
    cout << "\nBlock ID: " << block.id;
    cout << "\nBlock Size: " << block.size << " KB";
    cout << "\nRemaining Memory: "
         << totalMemory - usedMemory << " KB\n";
}

void MemoryManager::deallocateMemory(int id) {

    for (auto &block : blocks) {

        if (block.id == id && block.allocated) {

            block.allocated = false;
            usedMemory -= block.size;

            cout << "\nMemory block " << id
                 << " deallocated successfully.";

            cout << "\nReleased Memory: "
                 << block.size << " KB";

            cout << "\nAvailable Memory: "
                 << totalMemory - usedMemory << " KB\n";

            return;
        }
    }

    cout << "\nBlock not found or already deallocated.\n";
}

void MemoryManager::displayMemory() {

    cout << "\n========== MEMORY BLOCKS ==========\n";

    if (blocks.empty()) {
        cout << "No memory blocks available.\n";
    }
    else {

        for (const auto &block : blocks) {

            cout << "Block ID: " << block.id
                 << " | Size: " << block.size << " KB"
                 << " | Status: "
                 << (block.allocated ? "Allocated" : "Free")
                 << '\n';
        }
    }

    double utilization =
        static_cast<double>(usedMemory) / totalMemory * 100;

    int usedBars =
        static_cast<int>(utilization / 100 * 40);

    cout << "\n========== MEMORY SUMMARY ==========\n";

    cout << "Total Memory: "
         << totalMemory << " KB\n";

    cout << "Used Memory: "
         << usedMemory << " KB\n";

    cout << "Available Memory: "
         << totalMemory - usedMemory << " KB\n";

    cout << fixed << setprecision(2);

    cout << "Memory Utilization: "
         << utilization << "%\n";

    cout << "\n========== MEMORY VISUALIZATION ==========\n";

    cout << "[";

    for (int i = 0; i < 40; i++) {

        if (i < usedBars) {
            cout << "#";
        }
        else {
            cout << "-";
        }
    }

    cout << "]\n";

    cout << "# = Used Memory | - = Available Memory\n";
}
