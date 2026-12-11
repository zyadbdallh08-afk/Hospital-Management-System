#ifndef SEARCH_ALGORITHMS_H
#define SEARCH_ALGORITHMS_H

// Owner: Abdelrahman Ahmed Sayed - searching (Lec 9)
// Both functions count key comparisons, the measure used in the lecture analysis.

// Works on any list, sorted or not. Best 1, worst n, average about n/2. O(n)
template <class Type>
int seqSearch(const Type list[], int length, const Type& item, int& comparisons) {
    comparisons = 0;
    for (int loc = 0; loc < length; loc++) {
        comparisons++;
        if (list[loc] == item) return loc;
    }
    return -1;
}

// Needs a sorted list. Halves the range each time: at most about 2*log2(n) + 2. O(log n)
template <class Type>
int binarySearch(const Type list[], int length, const Type& item, int& comparisons) {
    int first = 0, last = length - 1;
    comparisons = 0;
    while (first <= last) {
        int mid = (first + last) / 2;
        comparisons++;
        if (list[mid] == item) return mid;
        comparisons++;
        if (list[mid] > item) last = mid - 1;
        else first = mid + 1;
    }
    return -1;
}

#endif
