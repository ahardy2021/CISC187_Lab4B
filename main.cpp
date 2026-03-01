#include <iostream>
#include <random>
#include "sort.hpp"

int main() {
    // prompt the user to ask which part
}

std::random_device rd;
std::mt19937 gen(rd());

template<typename T>
void partA(const T arr[], const size_t len) {
    SORT_INFO algo_choice = sort_choose(arr, len);
    // I don't really care about best/average/worst.
    // Best gets given to selection, and everything else can be whatever.
    // But, I try to be fair.

    if (std::abs(algo_choice.power) == (len * (len - 1)) / 2) {
        printf(algo_choice.type == SELECTION ? "Worst case" : "Best case");
    }
    printf("Average case");
}

void partB(const size_t len = 50) {
    int arr[len];
    std::cout
        << "Please input 50 integers each separated by 1 space or newline or tab"
        << " or whatever else that's a valid token delimiter"
        << std::endl;
    for (int & i : arr) {
        std::cin >> i;
    }

    return partA(arr, len);
}