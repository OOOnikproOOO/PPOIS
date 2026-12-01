/**
 * @file test_pancake_sort.cpp
 * @brief Unit tests for SimplePancakeSort template algorithm.
 * @author Nikita Momot
 * @date 2026
 */

#include <gtest/gtest.h>
#include <algorithm>
#include <functional>
#include <numeric>
#include <random>
#include <string>
#include <vector>
#include "ProductItem.h"
#include "SimplePancakeSort.h"

namespace {

std::vector<int> GenerateRandomIntegersForPancake(std::size_t count, unsigned int seed, int min_v, int max_v) {
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> dist(min_v, max_v);
    std::vector<int> values(count);
    for (std::size_t idx = 0; idx < count; idx++)
        values[idx] = dist(rng);
    
    return values;
}

}  // namespace

TEST(SimplePancakeSortTest, EmptyAndSingleElementEdgeCases) {
    std::vector<int> empty_vec;
    SimplePancakeSort(empty_vec);
    EXPECT_TRUE(empty_vec.empty());

    int* null_ptr = nullptr;
    SimplePancakeSort(null_ptr, 0);
    SimplePancakeSort(null_ptr, 5);

    std::vector<int> single_vec = {42};
    SimplePancakeSort(single_vec);
    EXPECT_EQ(single_vec, std::vector<int>({42}));

    int single_raw[1] = {7};
    SimplePancakeSort(single_raw, 1);
    EXPECT_EQ(single_raw[0], 7);
}

TEST(SimplePancakeSortTest, ExhaustivePermutationsForSmallSizes) {
    for (int length = 2; length <= 6; length++) {
        std::vector<int> expected(length);
        std::iota(expected.begin(), expected.end(), 1);
        std::vector<int> permutation = expected;
        do {
            std::vector<int> copy = permutation;
            SimplePancakeSort(copy);
            ASSERT_EQ(copy, expected);
        } while (std::next_permutation(permutation.begin(), permutation.end()));
    }
}

TEST(SimplePancakeSortTest, SortsRawArraysFixedAndDynamic) {
    int fixed_arr[8] = {19, -3, 7, 7, 0, 42, -10, 5};
    SimplePancakeSort(fixed_arr);
    EXPECT_TRUE(std::is_sorted(std::begin(fixed_arr), std::end(fixed_arr)));

    double* dyn_array = new double[5]{3.14, 1.41, 2.71, -0.5, 2.71};
    SimplePancakeSort(dyn_array, 5);
    EXPECT_TRUE(std::is_sorted(dyn_array, dyn_array + 5));

    SimplePancakeSort(dyn_array, 5, std::greater<double>{});
    EXPECT_TRUE(std::is_sorted(dyn_array, dyn_array + 5, std::greater<double>{}));
    delete[] dyn_array;
}

TEST(SimplePancakeSortTest, SortsStringsAndSortedReversedInputs) {
    std::vector<std::string> words = {"delta", "alpha", "charlie", "bravo", "alpha"};
    std::vector<std::string> expected = words;
    std::sort(expected.begin(), expected.end());

    SimplePancakeSort(words);
    EXPECT_EQ(words, expected);

    std::vector<int> ascending(80);
    std::iota(ascending.begin(), ascending.end(), 0);
    std::vector<int> asc_copy = ascending;
    SimplePancakeSort(asc_copy);
    EXPECT_EQ(asc_copy, ascending);

    std::vector<int> descending(ascending.rbegin(), ascending.rend());
    SimplePancakeSort(descending);
    EXPECT_EQ(descending, ascending);
}

TEST(SimplePancakeSortTest, RandomArraysWithDuplicatesAndComparators) {
    std::vector<int> random_medium = GenerateRandomIntegersForPancake(180, 1337u, -25, 25);
    std::vector<int> expected_asc = random_medium;
    std::sort(expected_asc.begin(), expected_asc.end());

    std::vector<int> result_asc = random_medium;
    SimplePancakeSort(result_asc);
    EXPECT_EQ(result_asc, expected_asc);

    std::vector<int> expected_desc = random_medium;
    std::sort(expected_desc.begin(), expected_desc.end(), std::greater<int>{});

    SimplePancakeSort(random_medium, std::greater<int>{});
    EXPECT_EQ(random_medium, expected_desc);
}

TEST(SimplePancakeSortTest, SortsCustomUserClassInVectorAndArray) {
    std::vector<ProductItem> catalog = {
        ProductItem(103, "Monitor", 299.99, 5),
        ProductItem(101, "Mouse", 25.50, 4),
        ProductItem(104, "Keyboard", 79.00, 5),
        ProductItem(102, "Desk Pad", 25.50, 3)
    };

    std::vector<ProductItem> expected_default = catalog;
    std::sort(expected_default.begin(), expected_default.end());

    std::vector<ProductItem> sorted_default = catalog;
    SimplePancakeSort(sorted_default);
    EXPECT_EQ(sorted_default, expected_default);

    std::vector<ProductItem> by_rating = catalog;
    SimplePancakeSort(by_rating, ProductByRatingDescending{});
    EXPECT_EQ(by_rating.front().GetSkuId(), 104);
    EXPECT_EQ(by_rating.back().GetSkuId(), 102);

    ProductItem raw_catalog[4] = {catalog[0], catalog[1], catalog[2], catalog[3]};
    SimplePancakeSort(raw_catalog, ProductByTitleAscending{});
    EXPECT_EQ(raw_catalog[0].GetTitle(), "Desk Pad");
    EXPECT_EQ(raw_catalog[3].GetTitle(), "Mouse");
}