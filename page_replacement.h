#ifndef PAGE_REPLACEMENT_H
#define PAGE_REPLACEMENT_H

#include <vector>
#include <string>

using namespace std;

struct ReplacementResult {
    int pageFaults = 0;
    int pageHits = 0;
    double hitRatio = 0;
    double faultRatio = 0;
};

class PageReplacement {
public:
    ReplacementResult runAlgorithm(
        const vector<int>& referenceString,
        int frameCount,
        const string& algorithm,
        bool showTrace = true
    );

    void compareAlgorithms(
        const vector<int>& referenceString,
        int frameCount
    );
};

#endif
