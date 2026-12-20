
#include <iostream>
#include <vector>
#include <string>
#include "memory_manager.h"
#include "paging_manager.h"
#include "page_replacement.h"

using namespace std;

void displayMenu() {
    cout << "\n========================================\n";
    cout << "       MEMORY MANAGEMENT SYSTEM\n";
    cout << "========================================\n";

    cout << "\n1. Memory Allocation";
    cout << "\n2. Memory Deallocation";
    cout << "\n3. Display Memory Blocks";
    cout << "\n4. Initialize Paging";
    cout << "\n5. Display Page Table";
    cout << "\n6. Address Translation";
    cout << "\n7. Page Replacement Algorithms";
    cout << "\n8. Performance Comparison";
    cout << "\n9. Paging Statistics";
    cout << "\n0. Exit";

    cout << "\n\nEnter your choice: ";
}

int main() {
    MemoryManager memory;
    PagingManager paging;
    PageReplacement replacement;

    int choice, size, id;
    int pages, frames, pageSize, address;

    do {
        displayMenu();

        if (!(cin >> choice)) {
            cout << "\nInvalid input! Enter a number.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        switch (choice) {

            case 1:
                cout << "\nEnter memory size (KB): ";

                if (cin >> size) {
                    memory.allocateMemory(size);
                }
                else {
                    cout << "Invalid input!\n";
                    cin.clear();
                    cin.ignore(10000, '\n');
                }
                break;

            case 2:
                cout << "\nEnter block ID to deallocate: ";

                if (cin >> id) {
                    memory.deallocateMemory(id);
                }
                else {
                    cout << "Invalid input!\n";
                    cin.clear();
                    cin.ignore(10000, '\n');
                }
                break;

            case 3:
                memory.displayMemory();
                break;

            case 4: {
                int algorithmChoice;

                cout << "\n========== PAGE REPLACEMENT ==========\n";
                cout << "1. FIFO";
                cout << "\n2. LRU";
                cout << "\n3. Clock";
                cout << "\nSelect algorithm: ";

                if (!(cin >> algorithmChoice)) {
                    cout << "Invalid input!\n";
                    cin.clear();
                    cin.ignore(10000, '\n');
                    break;
                }

                if (algorithmChoice == 1) {
                    paging.setReplacementAlgorithm("FIFO");
                }
                else if (algorithmChoice == 2) {
                    paging.setReplacementAlgorithm("LRU");
                }
                else if (algorithmChoice == 3) {
                    paging.setReplacementAlgorithm("Clock");
                }
                else {
                    cout << "Invalid algorithm choice!\n";
                    break;
                }

                cout << "\nEnter number of pages: ";

                if (!(cin >> pages) || pages <= 0) {
                    cout << "Invalid number of pages!\n";
                    cin.clear();
                    cin.ignore(10000, '\n');
                    break;
                }

                cout << "Enter number of physical frames: ";

                if (!(cin >> frames) || frames <= 0) {
                    cout << "Invalid frame count!\n";
                    cin.clear();
                    cin.ignore(10000, '\n');
                    break;
                }

                cout << "Enter page size (bytes): ";

                if (!(cin >> pageSize) || pageSize <= 0) {
                    cout << "Invalid page size!\n";
                    cin.clear();
                    cin.ignore(10000, '\n');
                    break;
                }

                paging.initializePaging(pages, frames, pageSize);
                break;
            }

            case 5:
                paging.displayPageTable();
                break;

            case 6:
                cout << "\nEnter logical address: ";

                if (cin >> address) {
                    paging.translateAddress(address);
                }
                else {
                    cout << "Invalid address!\n";
                    cin.clear();
                    cin.ignore(10000, '\n');
                }
                break;

            case 7: {
                int algorithmChoice;
                int frameCount, n, page;

                vector<int> referenceString;
                string algorithm;

                cout << "\n========== PAGE REPLACEMENT ==========\n";
                cout << "1. FIFO";
                cout << "\n2. LRU";
                cout << "\n3. Optimal";
                cout << "\n4. Clock";
                cout << "\nSelect algorithm: ";

                if (!(cin >> algorithmChoice)) {
                    cout << "Invalid input!\n";
                    cin.clear();
                    cin.ignore(10000, '\n');
                    break;
                }

                switch (algorithmChoice) {
                    case 1:
                        algorithm = "FIFO";
                        break;
                    case 2:
                        algorithm = "LRU";
                        break;
                    case 3:
                        algorithm = "Optimal";
                        break;
                    case 4:
                        algorithm = "Clock";
                        break;
                    default:
                        cout << "Invalid algorithm choice!\n";
                        break;
                }

                if (algorithm.empty()) {
                    break;
                }

                cout << "Enter number of frames: ";

                if (!(cin >> frameCount) || frameCount <= 0) {
                    cout << "Invalid frame count!\n";
                    cin.clear();
                    cin.ignore(10000, '\n');
                    break;
                }

                cout << "Enter number of page references: ";

                if (!(cin >> n) || n <= 0) {
                    cout << "Invalid number of references!\n";
                    cin.clear();
                    cin.ignore(10000, '\n');
                    break;
                }

                cout << "Enter page reference string:\n";

                bool valid = true;

                for (int i = 0; i < n; i++) {
                    if (!(cin >> page) || page < 0) {
                        valid = false;
                        break;
                    }

                    referenceString.push_back(page);
                }

                if (!valid) {
                    cout << "Invalid reference string!\n";
                    cin.clear();
                    cin.ignore(10000, '\n');
                    break;
                }

                replacement.runAlgorithm(
                    referenceString,
                    frameCount,
                    algorithm
                );

                break;
            }

            case 8: {
                int frameCount, n, page;

                vector<int> referenceString;
                bool valid = true;

                cout << "\nEnter number of frames: ";

                if (!(cin >> frameCount) || frameCount <= 0) {
                    cout << "Invalid frame count!\n";
                    cin.clear();
                    cin.ignore(10000, '\n');
                    break;
                }

                cout << "Enter number of page references: ";

                if (!(cin >> n) || n <= 0) {
                    cout << "Invalid number of references!\n";
                    cin.clear();
                    cin.ignore(10000, '\n');
                    break;
                }

                cout << "Enter page reference string:\n";

                for (int i = 0; i < n; i++) {
                    if (!(cin >> page) || page < 0) {
                        valid = false;
                        break;
                    }

                    referenceString.push_back(page);
                }

                if (!valid) {
                    cout << "Invalid reference string!\n";
                    cin.clear();
                    cin.ignore(10000, '\n');
                    break;
                }

                replacement.compareAlgorithms(
                    referenceString,
                    frameCount
                );

                break;
            }

            case 9:
                paging.displayPagingStatistics();
                break;

            case 0:
                cout << "\nExiting Memory Management System...\n";
                break;

            default:
                cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
