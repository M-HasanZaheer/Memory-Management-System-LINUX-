
#ifndef PAGING_MANAGER_H
#define PAGING_MANAGER_H

#include <vector>
#include <string>

using namespace std;

class PagingManager {
private:
    int pageSize;
    int totalFrames;

    int pageFaults;
    int pageHits;
    int fifoPointer;
    int clockPointer;
    int accessCounter;

    vector<int> pageTable;
    vector<int> frames;
    vector<int> lastUsed;
    vector<int> referenceBits;

    string replacementAlgorithm;

    int findFreeFrame();
    int findReplacementFrame(int currentPage);

public:
    PagingManager();

    void initializePaging(int pages, int frameCount, int size);

    void displayPageTable();

    void translateAddress(int logicalAddress);

    void setReplacementAlgorithm(const string& algorithm);

    bool isInitialized() const;

    void displayPagingStatistics();
};

#endif
