#pragma once
#include <algorithm>
#include <vector>

template<typename T, typename Condition>
std::vector<T> filterList(const std::vector<T>& items, Condition condition) {
    std::vector<T> result;
    for (const T& item : items) {
        if (condition(item)) result.push_back(item);
    }
    return result;
}

template<typename T>
void sortByValue(std::vector<T*>& items) {
    std::sort(items.begin(), items.end(), [](const T* a, const T* b) { return *a < *b; });
}
