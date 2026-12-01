/**
 * @file ProductItem.cpp
 * @brief Implementation of the ProductItem class.
 * @author Nikita Momot
 * @date 2026
 */

#include "ProductItem.h"
#include <cmath>
#include <iomanip>
#include <stdexcept>
#include <tuple>

namespace {

constexpr double kPriceEpsilon = 0.001;
constexpr int kDefaultSkuId = 0;
constexpr double kDefaultPrice = 0.0;
constexpr int kDefaultRating = 5;

}

ProductItem::ProductItem() : sku_id_(kDefaultSkuId), title_("Unnamed"), price_(kDefaultPrice), rating_(kDefaultRating) {}

ProductItem::ProductItem(int sku_id, const std::string& title, double price, int rating) : sku_id_(sku_id), title_(title), price_(price), rating_(rating) {
    if (title.empty())
        throw std::invalid_argument("Product title cannot be empty.");
    
    if (price < kMinPrice)
        throw std::invalid_argument("Product price cannot be negative.");
    
    if (rating < kMinRating || rating > kMaxRating)
        throw std::invalid_argument("Product rating must be between 1 and 5.");
}

int ProductItem::GetSkuId() const {
    return sku_id_;
}

const std::string& ProductItem::GetTitle() const {
    return title_;
}

double ProductItem::GetPrice() const {
    return price_;
}

int ProductItem::GetRating() const {
    return rating_;
}

bool ProductItem::operator==(const ProductItem& other) const {
    bool same_price = std::fabs(price_ - other.price_) < kPriceEpsilon;
    return sku_id_ == other.sku_id_ &&
           title_ == other.title_ &&
           same_price &&
           rating_ == other.rating_;
}

bool ProductItem::operator!=(const ProductItem& other) const {
    return !(*this == other);
}

bool ProductItem::operator<(const ProductItem& other) const {
    if (std::fabs(price_ - other.price_) >= kPriceEpsilon)
        return price_ < other.price_;
    
    return std::tie(title_, sku_id_, rating_) < std::tie(other.title_, other.sku_id_, other.rating_);
}

bool ProductItem::operator>(const ProductItem& other) const {
    return other < *this;
}

bool ProductItem::operator<=(const ProductItem& other) const {
    return !(other < *this);
}

bool ProductItem::operator>=(const ProductItem& other) const {
    return !(*this < other);
}

std::ostream& operator<<(std::ostream& os, const ProductItem& item) {
    os << "[#" << item.sku_id_ << "] " << item.title_ << " ($" << std::fixed << std::setprecision(2) << item.price_ << ", rating " << item.rating_ << "/5)";
    return os;
}

bool ProductByRatingDescending::operator()(const ProductItem& lhs, const ProductItem& rhs) const {
    if (lhs.GetRating() != rhs.GetRating())
        return lhs.GetRating() > rhs.GetRating();
    
    return lhs < rhs;
}

bool ProductByTitleAscending::operator()(const ProductItem& lhs, const ProductItem& rhs) const {
    if (lhs.GetTitle() != rhs.GetTitle())
        return lhs.GetTitle() < rhs.GetTitle();
    
    return lhs.GetSkuId() < rhs.GetSkuId();
}