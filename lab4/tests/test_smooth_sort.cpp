/**
 * @file test_smooth_sort.cpp
 * @brief Unit tests for SmoothSort template algorithm.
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
#include "SmoothSort.h"

namespace {

std::vector<int> GenerateRandomIntegersForSmooth(std::size_t count, unsigned int seed, int min_v, int max_v) {
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> dist(min_v, max_v);
    std::vector<int> values(count);
    for (std::size_t idx = 0; idx < count; idx++)
        values[idx] = dist(rng);
    
    return values;
}

}  // namespace

TEST(SmoothSortTest, EmptyAndSingleElementEdgeCases) {
    std::vector<int> empty_vec;
    SmoothSort(empty_vec);
    EXPECT_TRUE(empty_vec.empty());

    int* null_ptr = nullptr;
    SmoothSort(null_ptr, 0);
    SmoothSort(null_ptr, 5);

    std::vector<int> single_vec = {42};
    SmoothSort(single_vec);
    EXPECT_EQ(single_vec, std::vector<int>({42}));

    int single_raw[1] = {7};
    SmoothSort(single_raw, 1);
    EXPECT_EQ(single_raw[0], 7);
}

TEST(SmoothSortTest, ExhaustivePermutationsForSmallSizes) {
    for (int length = 2; length <= 7; length++) {
        std::vector<int> expected(length);
        std::iota(expected.begin(), expected.end(), 1);
        std::vector<int> permutation = expected;
        do {
            std::vector<int> copy = permutation;
            SmoothSort(copy);
            ASSERT_EQ(copy, expected);
        } while (std::next_permutation(permutation.begin(), permutation.end()));
    }
}

TEST(SmoothSortTest, SortsRawArraysFixedAndDynamic) {
    int fixed_arr[8] = {19, -3, 7, 7, 0, 42, -10, 5};
    SmoothSort(fixed_arr);
    EXPECT_TRUE(std::is_sorted(std::begin(fixed_arr), std::end(fixed_arr)));

    int dyn_ints[14] = {14, 1, 9, 2, 13, 3, 12, 4, 11, 5, 10, 6, 8, 7};
    SmoothSort(dyn_ints, 14);
    EXPECT_TRUE(std::is_sorted(dyn_ints, dyn_ints + 14));

    double* null_dbl = nullptr;
    SmoothSort(null_dbl, 0);
    SmoothSort(null_dbl, 4, std::greater<double>{});
    double single_dbl[1] = {2.5};
    SmoothSort(single_dbl, 1);
    SmoothSort(single_dbl, 1, std::greater<double>{});

    double* dyn_array = new double[16]{
        3.14, 1.41, 2.71, -0.5, 2.71, 9.8, -4.2, 0.0,
        15.3, 7.7, -9.1, 6.2, 1.41, 11.0, -2.3, 5.5
    };
    SmoothSort(dyn_array, 16);
    EXPECT_TRUE(std::is_sorted(dyn_array, dyn_array + 16));
    SmoothSort(dyn_array, 16);
    EXPECT_TRUE(std::is_sorted(dyn_array, dyn_array + 16));

    SmoothSort(dyn_array, 16, std::greater<double>{});
    EXPECT_TRUE(std::is_sorted(dyn_array, dyn_array + 16, std::greater<double>{}));
    SmoothSort(dyn_array, 16, std::greater<double>{});
    EXPECT_TRUE(std::is_sorted(dyn_array, dyn_array + 16, std::greater<double>{}));
    delete[] dyn_array;
}

TEST(SmoothSortTest, SortsStringsAndSortedReversedInputs) {
    std::vector<std::string> empty_words;
    SmoothSort(empty_words);
    EXPECT_TRUE(empty_words.empty());

    std::vector<std::string> single_word = {"only"};
    SmoothSort(single_word);
    EXPECT_EQ(single_word[0], "only");

    std::vector<std::string> words = {
        "delta", "alpha", "charlie", "bravo", "alpha", "zulu", "echo", "foxtrot",
        "golf", "hotel", "india", "juliet", "kilo", "lima", "mike", "november"
    };
    std::vector<std::string> expected = words;
    std::sort(expected.begin(), expected.end());

    SmoothSort(words);
    EXPECT_EQ(words, expected);
    SmoothSort(words);
    EXPECT_EQ(words, expected);

    std::vector<std::string> reversed_words(words.rbegin(), words.rend());
    SmoothSort(reversed_words);
    EXPECT_EQ(reversed_words, expected);

    std::vector<int> ascending(120);
    std::iota(ascending.begin(), ascending.end(), 0);
    std::vector<int> asc_copy = ascending;
    SmoothSort(asc_copy);
    EXPECT_EQ(asc_copy, ascending);

    std::vector<int> descending(ascending.rbegin(), ascending.rend());
    SmoothSort(descending);
    EXPECT_EQ(descending, ascending);
}

TEST(SmoothSortTest, LargeRandomArraysWithDuplicatesAndComparators) {
    std::vector<int> random_large = GenerateRandomIntegersForSmooth(600, 2026u, -50, 50);
    std::vector<int> expected_asc = random_large;
    std::sort(expected_asc.begin(), expected_asc.end());

    std::vector<int> result_asc = random_large;
    SmoothSort(result_asc);
    EXPECT_EQ(result_asc, expected_asc);

    std::vector<int> expected_desc = random_large;
    std::sort(expected_desc.begin(), expected_desc.end(), std::greater<int>{});

    SmoothSort(random_large, std::greater<int>{});
    EXPECT_EQ(random_large, expected_desc);
}

TEST(SmoothSortTest, SortsCustomUserClassInVectorAndArray) {
    std::vector<ProductItem> empty_catalog;
    SmoothSort(empty_catalog);
    SmoothSort(empty_catalog, ProductByRatingDescending{});
    ProductItem* null_catalog = nullptr;
    SmoothSort(null_catalog, 0, ProductByTitleAscending{});

    std::vector<ProductItem> catalog = {
        ProductItem(103, "Monitor", 299.99, 5),
        ProductItem(101, "Mouse", 25.50, 4),
        ProductItem(104, "Keyboard", 79.00, 5),
        ProductItem(102, "Desk Pad", 25.50, 3),
        ProductItem(108, "Webcam", 64.99, 4),
        ProductItem(105, "Microphone", 120.00, 5),
        ProductItem(107, "Cable", 9.99, 2),
        ProductItem(106, "Router", 149.50, 3),
        ProductItem(110, "SSD", 89.00, 5),
        ProductItem(109, "Hub", 35.00, 4),
        ProductItem(112, "Speaker", 199.00, 1),
        ProductItem(111, "Charger", 19.99, 4)
    };

    std::vector<ProductItem> expected_default = catalog;
    std::sort(expected_default.begin(), expected_default.end());

    std::vector<ProductItem> sorted_default = catalog;
    SmoothSort(sorted_default);
    EXPECT_EQ(sorted_default, expected_default);

    std::vector<ProductItem> by_rating = catalog;
    SmoothSort(by_rating, ProductByRatingDescending{});
    EXPECT_TRUE(std::is_sorted(by_rating.begin(), by_rating.end(), ProductByRatingDescending{}));

    ProductItem raw_catalog[12] = {
        catalog[0], catalog[1], catalog[2], catalog[3], catalog[4], catalog[5],
        catalog[6], catalog[7], catalog[8], catalog[9], catalog[10], catalog[11]
    };
    SmoothSort(raw_catalog, ProductByTitleAscending{});
    EXPECT_TRUE(std::is_sorted(std::begin(raw_catalog), std::end(raw_catalog), ProductByTitleAscending{}));

    std::vector<ProductItem> ptr_by_title = catalog;
    SmoothSort(ptr_by_title.data(), ptr_by_title.size(), ProductByTitleAscending{});
    EXPECT_TRUE(std::is_sorted(ptr_by_title.begin(), ptr_by_title.end(), ProductByTitleAscending{}));
}