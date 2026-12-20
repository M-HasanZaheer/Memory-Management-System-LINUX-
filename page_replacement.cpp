
#include "page_replacement.h"
#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>

using namespace std;

ReplacementResult PageReplacement::runAlgorithm(
    const vector<int>& referenceString,
    int frameCount,
    const string& algorithm,
    bool showTrace
) {
    ReplacementResult result;

    if (frameCount <= 0 || referenceString.empty()) {
        cout << "\nInvalid frame count or reference string!\n";
        return result;
    }

    vector<int> frames(frameCount, -1);
    vector<int> lastUsed(frameCount, -1);
    vector<int> referenceBits(frameCount, 0);

    int pointer = 0;

    if (showTrace) {
        cout << "\n========== " << algorithm << " SIMULATION ==========\n";
        cout << "Page\tStatus\tFrames\n";
    }

    for (int step = 0; step < static_cast<int>(referenceString.size()); step++) {
        int page = referenceString[step];
        int position = -1;

        for (int i = 0; i < frameCount; i++) {
            if (frames[i] == page) {
                position = i;
                break;
            }
        }

        bool hit = (position != -1);

        if (hit) {
            result.pageHits++;
            lastUsed[position] = step;
            referenceBits[position] = 1;
        }
        else {
            result.pageFaults++;

            int replaceIndex = -1;

            for (int i = 0; i < frameCount; i++) {
                if (frames[i] == -1) {
                    replaceIndex = i;
                    break;
                }
            }

            if (replaceIndex == -1) {

                if (algorithm == "FIFO") {
                    replaceIndex = pointer;
                    pointer = (pointer + 1) % frameCount;
                }

                else if (algorithm == "LRU") {
                    replaceIndex = 0;

                    for (int i = 1; i < frameCount; i++) {
                        if (lastUsed[i] < lastUsed[replaceIndex]) {
                            replaceIndex = i;
                        }
                    }
                }

                else if (algorithm == "Optimal") {
                    int farthest = -1;

                    for (int i = 0; i < frameCount; i++) {
                        int nextUse = static_cast<int>(referenceString.size());

                        for (int j = step + 1;
                             j < static_cast<int>(referenceString.size()); j++) {

                            if (referenceString[j] == frames[i]) {
                                nextUse = j;
                                break;
                            }
                        }

                        if (nextUse > farthest) {
                            farthest = nextUse;
                            replaceIndex = i;
                        }
                    }
                }

                else if (algorithm == "Clock") {
                    while (referenceBits[pointer] == 1) {
                        referenceBits[pointer] = 0;
                        pointer = (pointer + 1) % frameCount;
                    }

                    replaceIndex = pointer;
                    pointer = (pointer + 1) % frameCount;
                }
            }

            frames[replaceIndex] = page;
            lastUsed[replaceIndex] = step;
            referenceBits[replaceIndex] = 1;
        }

        if (showTrace) {
            cout << page << "\t"
                 << (hit ? "HIT" : "FAULT") << "\t";

            for (int i = 0; i < frameCount; i++) {
                if (frames[i] == -1)
                    cout << "- ";
                else
                    cout << frames[i] << " ";
            }

            cout << '\n';
        }
    }

    int total = static_cast<int>(referenceString.size());

    result.hitRatio = static_cast<double>(result.pageHits) / total;
    result.faultRatio = static_cast<double>(result.pageFaults) / total;

    if (showTrace) {
        cout << "\nPage Hits: " << result.pageHits;
        cout << "\nPage Faults: " << result.pageFaults;
        cout << "\nHit Ratio: " << result.hitRatio * 100 << "%";
        cout << "\nFault Ratio: " << result.faultRatio * 100 << "%\n";
    }

    return result;
}

void PageReplacement::compareAlgorithms(
    const vector<int>& referenceString,
    int frameCount
) {
    if (referenceString.empty() || frameCount <= 0) {
        cout << "\nInvalid input for performance comparison!\n";
        return;
    }

    string algorithms[] = {"FIFO", "LRU", "Optimal", "Clock"};

    cout << "\n========== PERFORMANCE COMPARISON ==========\n";
    cout << "Frames: " << frameCount << '\n';
    cout << "Page References: " << referenceString.size() << "\n\n";

    cout << left << setw(15) << "Algorithm"
         << setw(12) << "Hits"
         << setw(12) << "Faults"
         << setw(15) << "Hit Ratio"
         << "Fault Ratio\n";

    cout << string(65, '-') << '\n';

    for (const string& algorithm : algorithms) {
        ReplacementResult result = runAlgorithm(
            referenceString,
            frameCount,
            algorithm,
            false
        );

        cout << left << setw(15) << algorithm
             << setw(12) << result.pageHits
             << setw(12) << result.pageFaults
             << setw(15) << fixed << setprecision(2)
             << result.hitRatio * 100
             << result.faultRatio * 100 << "%\n";
    }

    cout << "\nComparison completed successfully!\n";
}
