//
// Created by hardy on 2/24/2026.
//

#include "sort.hpp"
#include <cstring> // for memmove

// ===
// scratch for Lab 4A below

template<typename T>
constexpr bool compare(T a, T b) {return a > b;}

template<typename T>
constexpr void shift(T a[], size_t j) {a[j+1] = a[j];}

template<typename T>
void iSort(T arr[], const size_t len) {
    for (size_t i = 1; i < len; i++) {
        for (size_t j = i; j > 0; j--) {
            if (compare(arr[j], arr[j-1])) {
                swap(arr[j], arr[j-1]); // IMPLIES SHIFT
            } else break; // since sorted
        }
    }
}

// ====
// internals below

/// Swaps two l-values.
template<typename T>
void swap(T &a, T &b) noexcept {
    T _ = a;
    a = b;
    b = _;
}

// template<typename T>
// void pushBackTo(T arr[], const size_t to, const size_t from) {
//     // if (to < from) return pushFwdTo(arr, to, from);
//     T buf = arr[from];
//     memmove(&arr[to + 1], &arr[to], sizeof(T) * (from - to));
//     // test case: to = 2, from = 4, arr 0 1 2 3 4 5
//     // memmove(arr[2], arr[4], s * (4-2) = s * 1)
//     // -> 0 1 3 4 4 5
//     // move 2 elements, CORRECT
//     arr[to] = buf;
//     // -> 0 1 3 4 2 5
//     // CORRECT
// }

// template<typename T>
// void pushFwdTo(T arr[], const size_t to, const size_t from) {
//     T buf = arr[from];
//     memmove(&arr[from], &arr[from+1], sizeof(T) * (to - from));
//     arr[to] = buf;
// }

/// Pushes an element in an array to a particular position from a previous position
/// @param arr Array to be operated on
/// @param to index to push to
/// @param from index to take from
template<typename T>
void pushTo(T arr[], const size_t to, const size_t from) {
    if (from == to) return; // no work to be done
    T buf = arr[from];
    // CLion is telling me i can move this variable to the if statement.
    // I know I can, but that will make the code less legible.
    const bool pushBack = to < from;
    if (pushBack) {
        memmove(&arr[to + 1], &arr[to], (from - to) * sizeof(T));
    }
    else {
        memmove(&arr[from], &arr[from+1], (to - from) * sizeof(T));
    }
    arr[to] = buf;
}

// ====
// algos below


/// Generic insertion sort.
/// @param arr array to be sorted
/// @param len length of the array
template<typename T>
void insertion_sort(T arr[], const size_t len) {
    for (size_t i = 0; i < len; i++) {
        size_t minIdx = i;
        for (size_t j = i+1; j < len; j++) {
            if (arr[j] < arr[minIdx]) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            swap(arr[i], arr[minIdx]);
        }
    }
}

/// Generic selection sort.
/// @param arr array to be sorted
/// @param len length of the array
template<typename T>
void selection_sort(T arr[], const size_t len) {
    for (size_t sortedNs = 0; sortedNs < len; sortedNs++) {
        // because accounting for unsigned integers is a pain.
        // i know you don't have 2^64 bytes of RAM. you should not care.
        const size_t fromIdx = sortedNs+1;
        size_t toIdx = fromIdx; // next index
        for (; toIdx > 0; toIdx--) {
            if (arr[toIdx-1] < arr[fromIdx]) {
                // element we MIGHT go before
                // is less than the element we are moving
                break;
                // we shouldn't keep going
            }
        }

        pushTo(arr, toIdx, fromIdx);
        // yes it's a utility method
        // yes i defined it myself
        // i had the wrong signature at first, glad i fixed it
    }
}

/// Determines whether selection or insertion sort would be better.
///
/// Tries to be "fair"; should give each algorithm as an answer about half of the time,
/// following a truly random shuffle.
///
/// Prefers selection sort. Each RAM write for insertion sort fundamentally requires
/// a RAM read, and while insertion sort has a better best case, the average case
/// has the same number of reads as any case for selection sort. This essentially
/// only reduces write operations, but those should end up in L2/L3 cache regardless.
///
/// While this could be more specialized for an array of integers or numbers,
/// (for example, by taking their differences),
/// this solution tries to be as generic as possible and make no assumptions
/// about the nature of what it is (not) sorting.
///
/// @param arr array to be examined
/// @param len length of the array. is of type long long so i don't have to do typecasting
/// @return determination on the best sorting type. quicksort would be faster though...
template<typename T>
SORT_INFO sort_choose(const T arr[], const long long len) {
    // worst case for insertion sort is a reverse sorted array
    // worst case for selection sort is a reverse sorted array.
    // ok that's identical. great. very helpful. /sarcasm

    // if we want to actually make this sort generally applicable,
    // we can only analyze using comparison operators.
    // let's do that.

    // => arr[i] <=> arr[i+1] in [-1..1]
    long long cmpNext[len-1];
    for (long long i = 0; i < len-1; i++) {
        T curr = arr[i]; T next = arr[i+1];
        if (curr == next) {
            cmpNext[i] = 0;
            continue;
        }
        cmpNext[i] = curr < next ? -1 : 1;
        // this gives us the "runs" in the data
        // we use long long because we're going to do some math on it
    }

    // ALGORITHM START
    // given that we have runs of data, we can perform transforms on it
    // for example, i am worried about front-oriented data slowing things down,
    // so i'm going to apply the following:
    for (long long i = 0; i < len-1; i++) {
        cmpNext[i] *= i + 1;
    }
    // this biases the sum to be more concerned with
    // "will insertion sort need to reorder the front?"
    // by averaging out how many swaps need to be done for that element from where it is.
    // then we sum them up
    // if negative, they're more ordered than unordered (less than half potential swaps)
    // if positive, they're more ordered than unordered (more than half potential swaps)

    long long cmpSum = 0;
    for (size_t i = 0; i < len-1; i++) {
        cmpSum += cmpNext[i];
    }

    if (cmpSum >= 0) {
        return {SELECTION, cmpSum};
    }
    return {INSERTION, cmpSum};
}

template<typename T>
void doSort(T arr[], size_t len) {
    SORT_INFO info = sort_choose(arr, len);
    if (info.type == SELECTION) {
        selection_sort(arr, len);
    } else {
        insertion_sort(arr, len);
    }
}
