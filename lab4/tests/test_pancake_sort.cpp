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

    int raw_desc[10] = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    SimplePancakeSort(raw_desc, 10);
    EXPECT_TRUE(std::is_sorted(raw_desc, raw_desc + 10));

    double* null_dbl = nullptr;
    SimplePancakeSort(null_dbl, 0);
    SimplePancakeSort(null_dbl, 4, std::greater<double>{});
    double single_dbl[1] = {2.5};
    SimplePancakeSort(single_dbl, 1);
    SimplePancakeSort(single_dbl, 1, std::greater<double>{});

    double* dyn_array = new double[10]{9.8, 3.14, 1.41, 2.71, -0.5, 2.71, -4.2, 0.0, 7.7, 5.5};
    SimplePancakeSort(dyn_array, 10);
    EXPECT_TRUE(std::is_sorted(dyn_array, dyn_array + 10));
    SimplePancakeSort(dyn_array, 10);
    EXPECT_TRUE(std::is_sorted(dyn_array, dyn_array + 10));

    SimplePancakeSort(dyn_array, 10, std::greater<double>{});
    EXPECT_TRUE(std::is_sorted(dyn_array, dyn_array + 10, std::greater<double>{}));
    SimplePancakeSort(dyn_array, 10, std::greater<double>{});
    EXPECT_TRUE(std::is_sorted(dyn_array, dyn_array + 10, std::greater<double>{}));
    delete[] dyn_array;
}

TEST(SimplePancakeSortTest, SortsStringsAndSortedReversedInputs) {
    std::vector<std::string> empty_words;
    SimplePancakeSort(empty_words);
    EXPECT_TRUE(empty_words.empty());

    std::vector<std::string> single_word = {"only"};
    SimplePancakeSort(single_word);
    EXPECT_EQ(single_word[0], "only");

    std::vector<std::string> words = {"zulu", "delta", "alpha", "charlie", "bravo", "alpha", "echo", "foxtrot"};
    std::vector<std::string> expected = words;
    std::sort(expected.begin(), expected.end());

    SimplePancakeSort(words);
    EXPECT_EQ(words, expected);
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
    std::vector<ProductItem> empty_catalog;
    SimplePancakeSort(empty_catalog);
    SimplePancakeSort(empty_catalog, ProductByRatingDescending{});
    ProductItem* null_catalog = nullptr;
    SimplePancakeSort(null_catalog, 0, ProductByTitleAscending{});

    std::vector<ProductItem> catalog = {
        ProductItem(103, "Monitor", 299.99, 5),
        ProductItem(101, "Mouse", 25.50, 4),
        ProductItem(104, "Keyboard", 79.00, 5),
        ProductItem(102, "Desk Pad", 25.50, 3),
        ProductItem(105, "Microphone", 120.00, 5),
        ProductItem(106, "Adapter", 12.00, 2),
        ProductItem(107, "Webcam", 64.99, 4),
        ProductItem(108, "Cable", 9.99, 3)
    };

    std::vector<ProductItem> expected_default = catalog;
    std::sort(expected_default.begin(), expected_default.end());

    std::vector<ProductItem> sorted_default = catalog;
    SimplePancakeSort(sorted_default);
    EXPECT_EQ(sorted_default, expected_default);
    SimplePancakeSort(sorted_default);
    EXPECT_EQ(sorted_default, expected_default);

    std::vector<ProductItem> by_rating = catalog;
    SimplePancakeSort(by_rating, ProductByRatingDescending{});
    EXPECT_TRUE(std::is_sorted(by_rating.begin(), by_rating.end(), ProductByRatingDescending{}));

    ProductItem raw_catalog[8] = {
        catalog[0], catalog[1], catalog[2], catalog[3],
        catalog[4], catalog[5], catalog[6], catalog[7]
    };
    SimplePancakeSort(raw_catalog, ProductByTitleAscending{});
    EXPECT_TRUE(std::is_sorted(std::begin(raw_catalog), std::end(raw_catalog), ProductByTitleAscending{}));

    std::vector<ProductItem> ptr_by_title = catalog;
    SimplePancakeSort(ptr_by_title.data(), ptr_by_title.size(), ProductByTitleAscending{});
    EXPECT_TRUE(std::is_sorted(ptr_by_title.begin(), ptr_by_title.end(), ProductByTitleAscending{}));
}