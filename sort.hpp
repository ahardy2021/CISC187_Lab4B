//
// Created by hardy on 2/24/2026.
//

#ifndef LAB4_SORT_HPP
#define LAB4_SORT_HPP
#include <cstddef>

enum SORT_TYPE {
    INSERTION,
    SELECTION
};

struct SORT_INFO {
    SORT_TYPE type;
    long long power;
};

template<typename T>
void insertion_sort(T arr[], size_t len);

template<typename T>
void selection_sort(T arr[], size_t len);

template<typename T>
SORT_INFO sort_choose(const T arr[], long long len);

// ============================
// internals below

template<typename T>
void swap (T &a, T &b) noexcept;

// template<typename T>
// void pushBackTo(T arr[], size_t to, size_t from);
//
// template<typename T>
// void pushFwdTo(T arr[], size_t to, size_t from);

template<typename T>
void pushTo(T arr[], size_t to, size_t from);

template<typename T>
void doSort(T arr[], size_t len);

#endif //LAB4_SORT_HPP