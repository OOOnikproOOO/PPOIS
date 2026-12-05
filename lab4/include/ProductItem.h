/**
 * @file ProductItem.h
 * @brief Custom user-defined class for demonstrating generic sorting algorithms.
 * @author Nikita Momot
 * @date 2026
 */

#ifndef PRODUCT_ITEM_H
#define PRODUCT_ITEM_H

#include <iostream>
#include <string>

/**
 * @brief Represents a store catalog product item with SKU ID, title, price and rating.
 */
class ProductItem {
public:
    static constexpr int kMinRating = 1;
    static constexpr int kMaxRating = 5;
    static constexpr double kMinPrice = 0.0;

    /**
     * @brief Default constructor initializing a placeholder catalog item.
     */
    ProductItem();

    /**
     * @brief Parameterized constructor.
     * @param sku_id Unique numeric product identifier.
     * @param title Product name (must be non-empty).
     * @param price Unit price (must be non-negative).
     * @param rating Customer rating clamped/validated within [kMinRating, kMaxRating].
     */
    ProductItem(int sku_id, const std::string& title, double price, int rating);

    /** 
     * @brief Returns the numeric SKU identifier. 
     */
    int GetSkuId() const;

    /**
     * @brief Returns the product title.
     */
    const std::string& GetTitle() const;

    /**
     * @brief Returns the product unit price.
     */
    double GetPrice() const;

    /**
     * @brief Returns the product customer rating.
     */
    int GetRating() const;

    bool operator==(const ProductItem& other) const;
    bool operator!=(const ProductItem& other) const;
    bool operator<(const ProductItem& other) const;
    bool operator>(const ProductItem& other) const;
    bool operator<=(const ProductItem& other) const;
    bool operator>=(const ProductItem& other) const;

    friend std::ostream& operator<<(std::ostream& os, const ProductItem& item);

private:
    int sku_id_;
    std::string title_;
    double price_;
    int rating_;
};

/**
 * @brief Comparator functor sorting products by rating descending, then by price ascending.
 */
struct ProductByRatingDescending {
    bool operator()(const ProductItem& lhs, const ProductItem& rhs) const;
};

/**
 * @brief Comparator functor sorting products lexicographically by title ascending.
 */
struct ProductByTitleAscending {
    bool operator()(const ProductItem& lhs, const ProductItem& rhs) const;
};

#endif