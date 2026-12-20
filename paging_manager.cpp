
#include "paging_manager.h"
#include <iostream>
#include <algorithm>

using namespace std;

PagingManager::PagingManager() {
    pageSize = 0;
    totalFrames = 0;
    pageFaults = 0;
    pageHits = 0;
    fifoPointer = 0;
    clockPointer = 0;
    accessCounter = 0;
    replacementAlgorithm = "FIFO";
}

bool PagingManager::isInitialized() const {
    return pageSize > 0 && totalFrames > 0;
}

int PagingManager::findFreeFrame() {
    for (int i = 0; i < totalFrames; i++) {
        if (frames[i] == -1) {
            return i;
        }
    }

    return -1;
}

void PagingManager::setReplacementAlgorithm(const string& algorithm) {
    if (algorithm == "FIFO" || algorithm == "LRU" ||
        algorithm == "Optimal" || algorithm == "Clock") {

        replacementAlgorithm = algorithm;
        cout << "\nReplacement algorithm set to "
             << replacementAlgorithm << ".\n";
    }
    else {
        cout << "\nInvalid replacement algorithm!\n";
    }
}

void PagingManager::initializePaging(int pages, int frameCount, int size) {
    if (pages <= 0 || frameCount <= 0 || size <= 0) {
        cout << "\nInvalid paging configuration!\n";
        return;
    }

    pageSize = size;
    totalFrames = frameCount;

    pageTable.assign(pages, -1);
    frames.assign(frameCount, -1);
    lastUsed.assign(frameCount, -1);
    referenceBits.assign(frameCount, 0);

    pageFaults = 0;
    pageHits = 0;
    fifoPointer = 0;
    clockPointer = 0;
    accessCounter = 0;

    cout << "\nDemand Paging initialized successfully!\n";
    cout << "Total Pages: " << pages << '\n';
    cout << "Physical Frames: " << totalFrames << '\n';
    cout << "Page Size: " << pageSize << " bytes\n";
    cout << "Replacement Algorithm: "
         << replacementAlgorithm << '\n';
    cout << "Pages will be loaded when accessed.\n";
}

int PagingManager::findReplacementFrame(int) {
    if (replacementAlgorithm == "FIFO") {
        int selected = fifoPointer;
        fifoPointer = (fifoPointer + 1) % totalFrames;
        return selected;
    }

    if (replacementAlgorithm == "LRU") {
        int selected = 0;

        for (int i = 1; i < totalFrames; i++) {
            if (lastUsed[i] < lastUsed[selected]) {
                selected = i;
            }
        }

        return selected;
    }

    if (replacementAlgorithm == "Optimal") {
        cout << "\nOptimal replacement needs future page references.\n";
        cout << "For interactive access, using FIFO as a fallback.\n";

        int selected = fifoPointer;
        fifoPointer = (fifoPointer + 1) % totalFrames;
        return selected;
    }

    if (replacementAlgorithm == "Clock") {
        while (referenceBits[clockPointer] == 1) {
            referenceBits[clockPointer] = 0;
            clockPointer = (clockPointer + 1) % totalFrames;
        }

        int selected = clockPointer;
        clockPointer = (clockPointer + 1) % totalFrames;

        return selected;
    }

    return 0;
}

void PagingManager::displayPageTable() {
    if (!isInitialized()) {
        cout << "\nInitialize paging first!\n";
        return;
    }

    cout << "\n========== PAGE TABLE ==========\n";
    cout << "Page Number\tFrame Number\n";

    for (int i = 0; i < static_cast<int>(pageTable.size()); i++) {
        cout << i << "\t\t";

        if (pageTable[i] == -1) {
            cout << "Not Loaded\n";
        }
        else {
            cout << pageTable[i] << '\n';
        }
    }

    cout << "\n========== PHYSICAL FRAMES ==========\n";

    for (int i = 0; i < totalFrames; i++) {
        cout << "Frame " << i << ": ";

        if (frames[i] == -1) {
            cout << "Empty\n";
        }
        else {
            cout << "Page " << frames[i] << '\n';
        }
    }
}

void PagingManager::translateAddress(int logicalAddress) {
    if (!isInitialized()) {
        cout << "\nInitialize paging first!\n";
        return;
    }

    if (logicalAddress < 0) {
        cout << "\nInvalid logical address!\n";
        return;
    }

    int pageNumber = logicalAddress / pageSize;
    int offset = logicalAddress % pageSize;

    if (pageNumber >= static_cast<int>(pageTable.size())) {
        cout << "\nLogical address is outside the process address space!\n";
        return;
    }

    accessCounter++;

    int frameNumber = pageTable[pageNumber];

    if (frameNumber != -1) {
        pageHits++;

        cout << "\nPage HIT! Page is already in memory.\n";
    }
    else {
        pageFaults++;

        cout << "\nPAGE FAULT! Loading page "
             << pageNumber << "...\n";

        int replaceIndex = findFreeFrame();

        if (replaceIndex == -1) {
            replaceIndex = findReplacementFrame(pageNumber);

            int oldPage = frames[replaceIndex];
            pageTable[oldPage] = -1;

            cout << "Replacing page " << oldPage
                 << " from frame " << replaceIndex << ".\n";
        }

        frames[replaceIndex] = pageNumber;
        pageTable[pageNumber] = replaceIndex;

        cout << "Page " << pageNumber
             << " loaded into frame " << replaceIndex << ".\n";
    }

    lastUsed[frameNumber == -1 ? pageTable[pageNumber] : frameNumber] =
        accessCounter;

    referenceBits[pageTable[pageNumber]] = 1;

    frameNumber = pageTable[pageNumber];

    int physicalAddress = frameNumber * pageSize + offset;

    cout << "\n========== ADDRESS TRANSLATION ==========\n";
    cout << "Logical Address: " << logicalAddress << '\n';
    cout << "Page Number: " << pageNumber << '\n';
    cout << "Offset: " << offset << '\n';
    cout << "Frame Number: " << frameNumber << '\n';
    cout << "Physical Address: " << physicalAddress << '\n';
}

void PagingManager::displayPagingStatistics() {
    cout << "\n========== PAGING STATISTICS ==========\n";
    cout << "Page Hits: " << pageHits << '\n';
    cout << "Page Faults: " << pageFaults << '\n';

    int total = pageHits + pageFaults;

    if (total > 0) {
        cout << "Hit Ratio: "
             << static_cast<double>(pageHits) / total * 100 << "%\n";

        cout << "Fault Ratio: "
             << static_cast<double>(pageFaults) / total * 100 << "%\n";
    }
}
