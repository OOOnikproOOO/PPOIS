/**
 * @file SimplePancakeSort.h
 * @brief Generic Simple Pancake Sort algorithm for arrays and collections.
 * @author Nikita Momot
 * @date 2026
 */

#ifndef SIMPLE_PANCAKE_SORT_H
#define SIMPLE_PANCAKE_SORT_H

#include <algorithm>
#include <cstddef>
#include <functional>
#include <iterator>
#include <type_traits>
#include <vector>

namespace pancake_sort_detail {

constexpr std::size_t kMinSortableLength = 2;

/**
 * @brief Finds the index of the largest element in range [0, limit_size) according to comp.
 */
template <typename RandomIt, typename Compare>
std::size_t FindExtremeIndex(RandomIt first, std::size_t limit_size, Compare comp) {
    std::size_t extreme_index = 0;
    for (std::size_t idx = 1; idx < limit_size; idx++) {
        if (comp(first[extreme_index], first[idx]))
            extreme_index = idx;
    }

    return extreme_index;
}

/**
 * @brief Reverses a prefix of length prefix_size starting at first.
 */
template <typename RandomIt>
void FlipPrefix(RandomIt first, std::size_t prefix_size) {
    if (prefix_size < kMinSortableLength)
        return;
    
    std::reverse(first, first + static_cast<std::ptrdiff_t>(prefix_size));
}

}  // namespace pancake_sort_detail

/**
 * @brief Sorts random-access range [first, last) using the Simple Pancake Sort algorithm.
 * @tparam RandomIt Random-access iterator type.
 * @tparam Compare Binary comparison predicate returning true when lhs precedes rhs.
 */
template <typename RandomIt, typename Compare = std::less<>, std::enable_if_t<!std::is_integral_v<RandomIt> && !std::is_integral_v<Compare>, int> = 0>
void SimplePancakeSort(RandomIt first, RandomIt last, Compare comp = Compare{}) {
    auto distance = std::distance(first, last);
    if (distance < static_cast<decltype(distance)>(pancake_sort_detail::kMinSortableLength))
        return;
    
    std::size_t total_size = static_cast<std::size_t>(distance);
    for (std::size_t curr_size = total_size; curr_size > 1; curr_size--) {
        std::size_t max_index = pancake_sort_detail::FindExtremeIndex(first, curr_size, comp);
        if (max_index == curr_size - 1)
            continue;
        
        pancake_sort_detail::FlipPrefix(first, max_index + 1);
        pancake_sort_detail::FlipPrefix(first, curr_size);
    }
}

/**
 * @brief Overload of SimplePancakeSort for std::vector<T>.
 */
template <typename T, typename Compare = std::less<T>>
void SimplePancakeSort(std::vector<T>& items, Compare comp = Compare{}) {
    SimplePancakeSort(items.begin(), items.end(), comp);
}

/**
 * @brief Overload of SimplePancakeSort for raw C-style arrays given pointer and length.
 */
template <typename T, typename Compare = std::less<T>, std::enable_if_t<std::is_invocable_r_v<bool, Compare, const T&, const T&>, int> = 0>
void SimplePancakeSort(T* data, std::size_t size, Compare comp = Compare{}) {
    if (data == nullptr || size < pancake_sort_detail::kMinSortableLength)
        return;
    
    SimplePancakeSort(data, data + size, comp);
}

/**
 * @brief Overload of SimplePancakeSort for fixed-size C-style arrays T[Size].
 */
template <typename T, std::size_t Size, typename Compare = std::less<T>, std::enable_if_t<std::is_invocable_r_v<bool, Compare, const T&, const T&>, int> = 0>
void SimplePancakeSort(T (&data)[Size], Compare comp = Compare{}) {
    SimplePancakeSort(data, data + Size, comp);
}

#endif