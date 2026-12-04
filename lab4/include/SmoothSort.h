/**
 * @file SmoothSort.h
 * @brief Generic Dijkstra's Smoothsort algorithm for arrays and collections.
 * @author Nikita Momot
 * @date 2026
 */

#ifndef SMOOTH_SORT_H
#define SMOOTH_SORT_H

#include <cstddef>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
#include <utility>
#include <vector>

namespace smooth_sort_detail {

constexpr std::size_t kMinSortableLength = 2;
constexpr std::size_t kMinCompoundTreeOrder = 2;
constexpr std::size_t kLeonardoBaseUnit = 1;
constexpr std::size_t kOrderMergeThreshold = 2;

/**
 * @brief Generates Leonardo numbers L(n) = L(n-1) + L(n-2) + 1 sufficient for element_count.
 */
inline std::vector<std::size_t> BuildLeonardoSequence(std::size_t element_count) {
    std::vector<std::size_t> sequence = {kLeonardoBaseUnit, kLeonardoBaseUnit};
    while (sequence.back() < element_count) {
        std::size_t prev_first = sequence[sequence.size() - 1];
        std::size_t prev_second = sequence[sequence.size() - 2];
        std::size_t max_val = std::numeric_limits<std::size_t>::max();
        if (prev_first >= max_val - prev_second - kLeonardoBaseUnit)
            break;
        
        sequence.push_back(prev_first + prev_second + kLeonardoBaseUnit);
    }
    return sequence;
}

/**
 * @brief Finds the larger child of a compound Leonardo tree root (tree_order >= 2).
 */
template <typename RandomIt, typename Compare>
std::size_t LargerChildOfLeonardoTree(RandomIt first, std::size_t root_index, std::size_t tree_order, const std::vector<std::size_t>& leonardo_numbers, Compare comp, std::size_t& next_order) {
    std::size_t right_child = root_index - 1;
    std::size_t left_child = right_child - leonardo_numbers[tree_order - 2];
    if (comp(first[left_child], first[right_child])) {
        next_order = tree_order - 2;
        return right_child;
    }
    next_order = tree_order - 1;
    return left_child;
}

/**
 * @brief Restores max-heap invariant inside a single Leonardo tree rooted at root_index.
 */
template <typename RandomIt, typename Compare>
void SiftDown(RandomIt first, std::size_t root_index, std::size_t tree_order, const std::vector<std::size_t>& leonardo_numbers, Compare comp) {
    auto saved_root = std::move(first[root_index]);
    while (tree_order >= kMinCompoundTreeOrder) {
        std::size_t child_order = 0;
        std::size_t larger_child = LargerChildOfLeonardoTree(first, root_index, tree_order, leonardo_numbers, comp, child_order);
        if (!comp(saved_root, first[larger_child]))
            break;
        
        first[root_index] = std::move(first[larger_child]);
        root_index = larger_child;
        tree_order = child_order;
    }
    first[root_index] = std::move(saved_root);
}

/**
 * @brief Checks whether the left neighboring tree root is strictly larger than saved_root and children.
 */
template <typename RandomIt, typename ValueType, typename Compare>
bool ShouldShiftRootLeft(RandomIt first, const ValueType& saved_root, std::size_t prev_root, std::size_t current_root, std::size_t current_order, bool is_trusty, const std::vector<std::size_t>& leonardo_numbers, Compare comp) {
    if (!comp(saved_root, first[prev_root]))
        return false;
    
    if (current_order >= kMinCompoundTreeOrder && !is_trusty) {
        std::size_t ignored_order = 0;
        std::size_t larger_child = LargerChildOfLeonardoTree(first, current_root, current_order, leonardo_numbers, comp, ignored_order);
        if (comp(first[prev_root], first[larger_child]))
            return false;
    }
    return true;
}

/**
 * @brief Balances root ordering across the Leonardo forest from right to left, then sifts down.
 */
template <typename RandomIt, typename Compare>
void Trinkle(RandomIt first, std::size_t root_index, const std::vector<std::size_t>& tree_orders, std::size_t active_tree_count, bool is_trusty, const std::vector<std::size_t>& leonardo_numbers, Compare comp) {
    std::size_t tree_position = active_tree_count - 1;
    std::size_t current_root = root_index;
    auto saved_root = std::move(first[current_root]);
    while (tree_position > 0) {
        std::size_t current_order = tree_orders[tree_position];
        std::size_t prev_root = current_root - leonardo_numbers[current_order];
        if (!ShouldShiftRootLeft(first, saved_root, prev_root, current_root, current_order, is_trusty, leonardo_numbers, comp))
            break;
        
        first[current_root] = std::move(first[prev_root]);
        current_root = prev_root;
        tree_position--;
        is_trusty = false;
    }
    first[current_root] = std::move(saved_root);
    if (!is_trusty)
        SiftDown(first, current_root, tree_orders[tree_position], leonardo_numbers, comp);
}

/**
 * @brief Updates Leonardo heap forest orders when appending the next element.
 */
inline void AppendOrderToHeap(std::vector<std::size_t>& tree_orders) {
    std::size_t count = tree_orders.size();
    if (count >= kOrderMergeThreshold && tree_orders[count - 2] == tree_orders[count - 1] + 1) {
        std::size_t merged_order = tree_orders[count - 2] + 1;
        tree_orders.pop_back();
        tree_orders.back() = merged_order;
        return;
    }
    std::size_t next_order = (!tree_orders.empty() && tree_orders.back() == 1) ? 0 : 1;
    tree_orders.push_back(next_order);
}

/**
 * @brief Determines if the rightmost Leonardo tree will later merge into a larger tree.
 */
inline bool CanTreeBeAbsorbedLater(std::size_t current_index, std::size_t total_size, std::size_t current_order, const std::vector<std::size_t>& leonardo_numbers) {
    std::size_t remaining = total_size - 1 - current_index;
    if (current_order == 0)
        return remaining >= 1;
    
    std::size_t needed = leonardo_numbers[current_order - 1] + 1;
    return remaining >= needed;
}

/**
 * @brief Phase 1 of Smoothsort: builds an ordered forest of Leonardo max-heaps.
 */
template <typename RandomIt, typename Compare>
void BuildLeonardoHeap(RandomIt first, std::size_t total_size, std::vector<std::size_t>& tree_orders, const std::vector<std::size_t>& leonardo_numbers, Compare comp) {
    for (std::size_t idx = 0; idx < total_size; idx++) {
        AppendOrderToHeap(tree_orders);
        std::size_t current_order = tree_orders.back();
        if (CanTreeBeAbsorbedLater(idx, total_size, current_order, leonardo_numbers))
            SiftDown(first, idx, current_order, leonardo_numbers, comp);
        else
            Trinkle(first, idx, tree_orders, tree_orders.size(), false, leonardo_numbers, comp);
    }
}

/**
 * @brief Phase 2 of Smoothsort: extracts roots from right to left while preserving heap order.
 */
template <typename RandomIt, typename Compare>
void DrainLeonardoHeap(RandomIt first, std::size_t total_size, std::vector<std::size_t>& tree_orders, const std::vector<std::size_t>& leonardo_numbers, Compare comp) {
    for (std::size_t last_index = total_size - 1; last_index > 0; last_index--) {
        std::size_t popped_order = tree_orders.back();
        tree_orders.pop_back();
        if (popped_order < kMinCompoundTreeOrder)
            continue;
        
        std::size_t left_order = popped_order - 1;
        std::size_t right_order = popped_order - 2;
        std::size_t right_root = last_index - 1;
        std::size_t left_root = right_root - leonardo_numbers[right_order];
        tree_orders.push_back(left_order);
        Trinkle(first, left_root, tree_orders, tree_orders.size(), true, leonardo_numbers, comp);
        tree_orders.push_back(right_order);
        Trinkle(first, right_root, tree_orders, tree_orders.size(), true, leonardo_numbers, comp);
    }
}

}  // namespace smooth_sort_detail

/**
 * @brief Sorts random-access range [first, last) using Dijkstra's Smoothsort algorithm.
 * @tparam RandomIt Random-access iterator type.
 * @tparam Compare Binary comparison predicate returning true when lhs precedes rhs.
 */
template <typename RandomIt, typename Compare = std::less<>, std::enable_if_t<!std::is_integral_v<RandomIt> && !std::is_integral_v<Compare>, int> = 0>
void SmoothSort(RandomIt first, RandomIt last, Compare comp = Compare{}) {
    auto distance = std::distance(first, last);
    if (distance < static_cast<decltype(distance)>(smooth_sort_detail::kMinSortableLength))
        return;
    
    std::size_t total_size = static_cast<std::size_t>(distance);
    std::vector<std::size_t> leonardo_numbers = smooth_sort_detail::BuildLeonardoSequence(total_size);
    std::vector<std::size_t> tree_orders;
    tree_orders.reserve(leonardo_numbers.size());
    smooth_sort_detail::BuildLeonardoHeap(first, total_size, tree_orders, leonardo_numbers, comp);
    smooth_sort_detail::DrainLeonardoHeap(first, total_size, tree_orders, leonardo_numbers, comp);
}

/**
 * @brief Overload of SmoothSort for std::vector<T>.
 */
template <typename T, typename Compare = std::less<T>>
void SmoothSort(std::vector<T>& items, Compare comp = Compare{}) {
    SmoothSort(items.begin(), items.end(), comp);
}

/**
 * @brief Overload of SmoothSort for raw C-style arrays given pointer and length.
 */
template <typename T, typename Compare = std::less<T>, std::enable_if_t<std::is_invocable_r_v<bool, Compare, const T&, const T&>, int> = 0>
void SmoothSort(T* data, std::size_t size, Compare comp = Compare{}) {
    if (data == nullptr || size < smooth_sort_detail::kMinSortableLength)
        return;
    
    SmoothSort(data, data + size, comp);
}

/**
 * @brief Overload of SmoothSort for fixed-size C-style arrays T[Size].
 */
template <typename T, std::size_t Size, typename Compare = std::less<T>, std::enable_if_t<std::is_invocable_r_v<bool, Compare, const T&, const T&>, int> = 0>
void SmoothSort(T (&data)[Size], Compare comp = Compare{}) {
    SmoothSort(data, data + Size, comp);
}

#endif