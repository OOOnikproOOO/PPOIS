/**
 * @file test_product_item.cpp
 * @brief Unit tests for ProductItem, comparators and domain exception types.
 * @author Nikita Momot
 * @date 2026
 */

#include <gtest/gtest.h>
#include <sstream>
#include <stdexcept>
#include "ProductItem.h"

TEST(ProductItemTest, DefaultAndParameterizedConstruction) {
    ProductItem def_item;
    EXPECT_EQ(def_item.GetSkuId(), 0);
    EXPECT_EQ(def_item.GetTitle(), "Unnamed");
    EXPECT_DOUBLE_EQ(def_item.GetPrice(), 0.0);
    EXPECT_EQ(def_item.GetRating(), 5);

    ProductItem laptop(101, "Ultrabook", 1299.50, 4);
    EXPECT_EQ(laptop.GetSkuId(), 101);
    EXPECT_EQ(laptop.GetTitle(), "Ultrabook");
    EXPECT_DOUBLE_EQ(laptop.GetPrice(), 1299.50);
    EXPECT_EQ(laptop.GetRating(), 4);
}

TEST(ProductItemTest, ValidationThrowsOnInvalidArguments) {
    EXPECT_THROW(ProductItem(1, "", 10.0, 5), std::invalid_argument);
    EXPECT_THROW(ProductItem(1, "Mouse", -5.0, 5), std::invalid_argument);
    EXPECT_THROW(ProductItem(1, "Mouse", 10.0, 0), std::invalid_argument);
    EXPECT_THROW(ProductItem(1, "Mouse", 10.0, 6), std::invalid_argument);
}

TEST(ProductItemTest, ComparisonOperatorsAndStreamFormatting) {
    ProductItem cheap(10, "Cable", 5.00, 4);
    ProductItem same_cheap(10, "Cable", 5.00, 4);
    ProductItem same_price_alpha(12, "Adapter", 5.00, 5);
    ProductItem pricey(15, "Monitor", 250.00, 5);

    EXPECT_EQ(cheap, same_cheap);
    EXPECT_NE(cheap, pricey);
    EXPECT_LT(same_price_alpha, cheap);
    EXPECT_LT(cheap, pricey);
    EXPECT_GT(pricey, cheap);
    EXPECT_LE(cheap, same_cheap);
    EXPECT_GE(pricey, cheap);

    ProductItem cent_lower(16, "Pencil", 14.99, 4);
    ProductItem cent_higher(17, "Pencil", 15.00, 4);
    EXPECT_LT(cent_lower, cent_higher);
    EXPECT_NE(cent_lower, cent_higher);

    std::ostringstream out_stream;
    out_stream << pricey;
    EXPECT_NE(out_stream.str().find("[#15] Monitor ($250.00, rating 5/5)"), std::string::npos);
}

TEST(ProductItemTest, CustomFunctorsOrderProducts) {
    ProductItem top_rated(2, "Keyboard", 90.0, 5);
    ProductItem mid_rated(1, "Headset", 60.0, 4);
    ProductItem tie_rated(3, "Webcam", 70.0, 4);

    ProductByRatingDescending by_rating;
    EXPECT_TRUE(by_rating(top_rated, mid_rated));
    EXPECT_TRUE(by_rating(mid_rated, tie_rated));

    ProductByTitleAscending by_title;
    EXPECT_TRUE(by_title(mid_rated, top_rated));
    ProductItem same_title_low_sku(1, "Keyboard", 50.0, 3);
    EXPECT_TRUE(by_title(same_title_low_sku, top_rated));
}