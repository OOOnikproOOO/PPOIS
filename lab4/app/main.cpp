/**
 * @file main.cpp
 * @brief Console interactive interface for Lab 4.
 * @author Nikita Momot
 * @date 2026
 */

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "ProductItem.h"
#include "SimplePancakeSort.h"
#include "SmoothSort.h"

static constexpr int kMenuWidth = 64;
static constexpr int kRandomMinInt = -100;
static constexpr int kRandomMaxInt = 100;
static constexpr double kRandomMinReal = -100.0;
static constexpr double kRandomMaxReal = 100.0;
static constexpr double kRoundScale = 100.0;
static constexpr std::size_t kMinInputElements = 2;
static constexpr std::size_t kMaxAutoElements = 50;
static constexpr int kMaxProductCount = 20;
static constexpr int kMaxSkuNumber = 999;
static constexpr int kMinSkuNumber = 100;

enum class SequenceType {
    kInt,
    kDouble,
    kString
};

static std::mt19937& RandomGenerator() {
    static std::random_device rd;
    static unsigned int time_seed = static_cast<unsigned int>(
        std::chrono::steady_clock::now().time_since_epoch().count());
    static std::mt19937 generator(rd() ^ time_seed);
    return generator;
}

static void PrintDivider() {
    for (int idx = 0; idx < kMenuWidth; idx++)
        std::cout << "-";
    
    std::cout << "\n";
}

static void PrintRow(const std::string& text) {
    int max_len = kMenuWidth - 4;
    std::string safe = (static_cast<int>(text.length()) > max_len) ? text.substr(0, static_cast<std::size_t>(max_len)) : text;
    std::cout << "| " << safe;
    int padding = kMenuWidth - 3 - static_cast<int>(safe.length());
    for (int idx = 0; idx < padding; idx++)
        std::cout << " ";
    
    std::cout << "|\n";
}

static void PrintHeader(const std::string& title) {
    PrintDivider();
    int total_pad = kMenuWidth - 2 - static_cast<int>(title.length());
    int left_pad = std::max(0, total_pad / 2);
    int right_pad = std::max(0, total_pad - left_pad);
    std::cout << "|";
    for (int idx = 0; idx < left_pad; idx++)
        std::cout << " ";
    
    std::cout << title;
    for (int idx = 0; idx < right_pad; idx++)
        std::cout << " ";
    
    std::cout << "|\n";
    PrintDivider();
}

static void ClearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

static int ReadIntPrompt(const std::string& prompt) {
    int value = -1;
    std::cout << prompt;
    if (!(std::cin >> value)) {
        ClearInputBuffer();
        return -1;
    }
    ClearInputBuffer();
    std::cout << "\n";
    return value;
}

static std::size_t ReadCountInRange(const std::string& prompt, std::size_t min_val, std::size_t max_val) {
    while (true) {
        if (std::cin.eof())
            return min_val;
        
        int raw_val = ReadIntPrompt(prompt);
        if (raw_val >= static_cast<int>(min_val) && raw_val <= static_cast<int>(max_val))
            return static_cast<std::size_t>(raw_val);
        
        std::cout << "Please enter a number between " << min_val << " and " << max_val << ".\n";
    }
}

static std::vector<std::string> ReadTokensFromUser(const std::string& example_hint) {
    while (true) {
        std::cout << "Enter at least " << kMinInputElements << " elements\n";
        std::cout << "  " << example_hint << "\n";
        std::cout << "Input: ";
        std::string line;
        if (!std::getline(std::cin, line))
            return {};
        
        std::istringstream stream(line);
        std::vector<std::string> tokens;
        std::string token;
        while (stream >> token)
            tokens.push_back(token);
        
        if (tokens.size() >= kMinInputElements) {
            std::cout << "\n";
            return tokens;
        }
        std::cout << "Need at least " << kMinInputElements << " items. Please try again.\n\n";
    }
}

static bool TryParseInt(const std::string& token, int& result) {
    try {
        std::size_t processed = 0;
        int parsed = std::stoi(token, &processed, 10);
        if (processed != token.length()) {
            return false;
        }
        result = parsed;
        return true;
    } catch (...) {
        return false;
    }
}

static bool TryParseDouble(const std::string& token, double& result) {
    try {
        std::size_t processed = 0;
        double parsed = std::stod(token, &processed);
        if (processed != token.length() || !std::isfinite(parsed)) {
            return false;
        }
        result = parsed;
        return true;
    } catch (...) {
        return false;
    }
}

static SequenceType DetectSequenceType(const std::vector<std::string>& tokens) {
    bool all_ints = true;
    bool all_doubles = true;
    for (const std::string& token : tokens) {
        int dummy_int = 0;
        double dummy_double = 0.0;
        if (!TryParseInt(token, dummy_int))
            all_ints = false;
        
        if (!TryParseDouble(token, dummy_double))
            all_doubles = false;
    }
    if (all_ints)
        return SequenceType::kInt;
    
    return all_doubles ? SequenceType::kDouble : SequenceType::kString;
}

static std::vector<int> GenerateRandomInts(std::size_t count) {
    std::uniform_int_distribution<int> dist(kRandomMinInt, kRandomMaxInt);
    std::vector<int> values(count);
    for (std::size_t idx = 0; idx < count; idx++)
        values[idx] = dist(RandomGenerator());
    
    return values;
}

static std::vector<double> GenerateRandomDoubles(std::size_t count) {
    std::uniform_real_distribution<double> dist(kRandomMinReal, kRandomMaxReal);
    std::vector<double> values(count);
    for (std::size_t idx = 0; idx < count; idx++) 
        values[idx] = std::round(dist(RandomGenerator()) * kRoundScale) / kRoundScale;
    
    return values;
}

static std::vector<std::string> GenerateRandomStrings(std::size_t count) {
    static const std::vector<std::string> kWordPool = {
        "alpha", "bravo", "charlie", "delta", "echo", "foxtrot",
        "golf", "hotel", "india", "juliet", "kilo", "lima",
        "mike", "november", "oscar", "papa", "quebec", "romeo",
        "sierra", "tango"
    };
    std::uniform_int_distribution<std::size_t> dist(0, kWordPool.size() - 1);
    std::vector<std::string> values(count);
    for (std::size_t idx = 0; idx < count; idx++)
        values[idx] = kWordPool[dist(RandomGenerator())];
    
    return values;
}

static bool AskAscendingOrder() {
    while (true) {
        std::cout << "Choose sort order:\n";
        std::cout << "  1 - Ascending\n";
        std::cout << "  2 - Descending\n";
        if (std::cin.eof())
            return true;
        
        int order = ReadIntPrompt("Selected: ");
        if (order == 1)
            return true;
        
        if (order == 2)
            return false;
        
        std::cout << "Invalid selection. Enter 1 or 2.\n";
    }
}

template <typename T>
static void PrintSequence(const std::string& label, const T* data, std::size_t size) {
    std::cout << "  " << label << ": ";
    for (std::size_t idx = 0; idx < size; idx++)
        std::cout << data[idx] << " ";
    
    std::cout << "\n";
}

template <typename T>
static void RunVectorSort(const std::vector<T>& source, bool ascending) {
    std::vector<T> smooth_copy = source;
    std::vector<T> pancake_copy = source;
    std::string order_label = ascending ? "ascending" : "descending";

    PrintSequence("Before sorting                 ", source.data(), source.size());
    if (ascending) {
        SmoothSort(smooth_copy);
        SimplePancakeSort(pancake_copy);
    } else {
        SmoothSort(smooth_copy, std::greater<T>{});
        SimplePancakeSort(pancake_copy, std::greater<T>{});
    }
    PrintSequence("Smoothsort (" + order_label + ")         ", smooth_copy.data(), smooth_copy.size());
    PrintSequence("Simple pancake sort (" + order_label + ")", pancake_copy.data(), pancake_copy.size());
}

template <typename T>
static void RunRawArraySort(const std::vector<T>& source, bool ascending) {
    std::size_t count = source.size();
    std::unique_ptr<T[]> smooth_arr(new T[count]);
    std::unique_ptr<T[]> pancake_arr(new T[count]);
    std::copy(source.begin(), source.end(), smooth_arr.get());
    std::copy(source.begin(), source.end(), pancake_arr.get());
    std::string order_label = ascending ? "ascending" : "descending";

    PrintSequence("Before sorting C-array         ", source.data(), count);
    if (ascending) {
        SmoothSort(smooth_arr.get(), count);
        SimplePancakeSort(pancake_arr.get(), count);
    } else {
        SmoothSort(smooth_arr.get(), count, std::greater<T>{});
        SimplePancakeSort(pancake_arr.get(), count, std::greater<T>{});
    }
    PrintSequence("Smoothsort C-array (" + order_label + ")         ", smooth_arr.get(), count);
    PrintSequence("Simple pancake sort C-array (" + order_label + ")", pancake_arr.get(), count);
}

static void DispatchManualSort(bool use_vector, const std::vector<std::string>& tokens) {
    SequenceType detected = DetectSequenceType(tokens);
    bool ascending = AskAscendingOrder();

    if (detected == SequenceType::kInt) {
        std::cout << "Detected input type: int\n";
        std::vector<int> values;
        for (const std::string& token : tokens) {
            int parsed = 0;
            TryParseInt(token, parsed);
            values.push_back(parsed);
        }
        use_vector ? RunVectorSort(values, ascending) : RunRawArraySort(values, ascending);
        return;
    }
    if (detected == SequenceType::kDouble) {
        std::cout << "Detected input type: double\n";
        std::vector<double> values;
        for (const std::string& token : tokens) {
            double parsed = 0.0;
            TryParseDouble(token, parsed);
            values.push_back(parsed);
        }
        use_vector ? RunVectorSort(values, ascending) : RunRawArraySort(values, ascending);
        return;
    }
    std::cout << "Detected input type: std::string\n";
    use_vector ? RunVectorSort(tokens, ascending) : RunRawArraySort(tokens, ascending);
}

static int AskRandomDataType() {
    while (true) {
        std::cout << "Choose random element type:\n";
        std::cout << "  1 - Integer numbers [-100 .. 100]\n";
        std::cout << "  2 - Real numbers [-100.00 .. 100.00]\n";
        std::cout << "  3 - Random text strings\n";
        int kind = ReadIntPrompt("Selected: ");
        if (kind >= 1 && kind <= 3)
            return kind;
        
        std::cout << "Invalid choice. Enter 1, 2, or 3.\n";
    }
}

static void DispatchRandomSort(bool use_vector) {
    int data_kind = AskRandomDataType();
    std::size_t count = ReadCountInRange("Enter element count (2..50): ", kMinInputElements, kMaxAutoElements);
    bool ascending = AskAscendingOrder();

    if (data_kind == 1) {
        std::vector<int> values = GenerateRandomInts(count);
        use_vector ? RunVectorSort(values, ascending) : RunRawArraySort(values, ascending);
    } else if (data_kind == 2) {
        std::vector<double> values = GenerateRandomDoubles(count);
        use_vector ? RunVectorSort(values, ascending) : RunRawArraySort(values, ascending);
    } else {
        std::vector<std::string> values = GenerateRandomStrings(count);
        use_vector ? RunVectorSort(values, ascending) : RunRawArraySort(values, ascending);
    }
}

static void HandleSequenceMenu(bool use_vector) {
    std::string container_title = use_vector ? "Dynamic Collection: std::vector" : "Raw C-Style Array: T[]";
    std::string hint = use_vector ? "Example: 42 -7 15 0  |  3.5 -1.2 9.8  |  delta alpha charlie" : "Example: 19 -3 7 0    |  9.5 2.1 -4.0 |  zebra mango apple";

    while (true) {
        std::cout << "\n";
        PrintHeader(container_title);
        PrintRow(" 1 - Manual input (int, double, string)");
        PrintRow(" 2 - Random generation");
        PrintRow(" 0 - Back");
        PrintDivider();
        int mode = ReadIntPrompt("Selected: ");
        if (mode == 0)
            return;
        
        if (mode == 1) {
            std::vector<std::string> tokens = ReadTokensFromUser(hint);
            if (!tokens.empty())
                DispatchManualSort(use_vector, tokens);
        }
        else if (mode == 2)
            DispatchRandomSort(use_vector);
        else
            std::cout << "Invalid choice. Please enter 0, 1, or 2.\n";
    }
}

static ProductItem ReadSingleProductFromUser(std::size_t index) {
    while (true) {
        try {
            std::cout << "Product #" << (index + 1) << " (Example: SKU=204, Title=Keyboard, Price=110.50, Rating=5)\n";
            int sku_id = ReadIntPrompt("  SKU ID (integer, e.g. 101): ");
            std::cout << "  Title (e.g. Gaming Mouse): ";
            std::string title;
            std::getline(std::cin, title);

            std::cout << "  Price (e.g. 49.99): ";
            double price = -1.0;
            if (!(std::cin >> price)) {
                ClearInputBuffer();
                throw std::invalid_argument("Price must be a valid number.");
            }
            ClearInputBuffer();

            int rating = ReadIntPrompt("  Rating (1..5): ");
            return ProductItem(sku_id, title, price, rating);
        } catch (const std::exception& ex) {
            std::cout << "  Input error: " << ex.what() << " Please re-enter this product.\n\n";
        }
    }
}

static std::vector<ProductItem> ReadManualProducts() {
    std::size_t count = ReadCountInRange("How many products to enter (2..20): ", kMinInputElements, static_cast<std::size_t>(kMaxProductCount));
    std::vector<ProductItem> items;
    items.reserve(count);
    for (std::size_t idx = 0; idx < count; idx++)
        items.push_back(ReadSingleProductFromUser(idx));
   
    return items;
}

static std::vector<ProductItem> GenerateRandomProducts(std::size_t count) {
    static const std::vector<std::string> kCatalogNames = {
        "Mechanical Keyboard", "Gaming Mouse", "USB-C Hub", "HDMI Cable",
        "IPS Monitor", "NVMe SSD", "Studio Headphones", "Webcam HD",
        "Desk Pad", "Laptop Stand", "Wi-Fi Router", "Microphone USB"
    };
    std::uniform_int_distribution<int> sku_dist(kMinSkuNumber, kMaxSkuNumber);
    std::uniform_int_distribution<std::size_t> name_dist(0, kCatalogNames.size() - 1);
    std::uniform_real_distribution<double> price_dist(5.0, 250.0);
    std::uniform_int_distribution<int> rating_dist(ProductItem::kMinRating, ProductItem::kMaxRating);

    std::vector<ProductItem> items;
    items.reserve(count);
    for (std::size_t idx = 0; idx < count; idx++) {
        double rounded_price = std::round(price_dist(RandomGenerator()) * kRoundScale) / kRoundScale;
        items.emplace_back(sku_dist(RandomGenerator()), kCatalogNames[name_dist(RandomGenerator())], rounded_price, rating_dist(RandomGenerator()));
    }

    return items;
}

static void PrintProductList(const std::string& heading, const std::vector<ProductItem>& items) {
    std::cout << "  " << heading << ":\n";
    for (const ProductItem& item : items)
        std::cout << "    " << item << "\n";
    
    std::cout << "\n";
}

static void SortAndPrintProducts(const std::vector<ProductItem>& items) {
    while (true) {
        std::cout << "Choose sorting criterion for ProductItem:\n";
        std::cout << "  1 - Price ascending\n";
        std::cout << "  2 - Rating descending\n";
        std::cout << "  3 - Title ascending\n";
        int criterion = ReadIntPrompt("Selected: ");
        if (criterion < 1 || criterion > 3) {
            std::cout << "Invalid choice. Enter 1, 2, or 3.\n";
            continue;
        }
        PrintProductList("Original catalog", items);
        std::vector<ProductItem> smooth_items = items;
        std::vector<ProductItem> pancake_items = items;
        std::string label;
        if (criterion == 1) {
            label = "Price ascending";
            SmoothSort(smooth_items);
            SimplePancakeSort(pancake_items);
        } else if (criterion == 2) {
            label = "Rating descending";
            SmoothSort(smooth_items, ProductByRatingDescending{});
            SimplePancakeSort(pancake_items, ProductByRatingDescending{});
        } else {
            label = "Title ascending";
            SmoothSort(smooth_items, ProductByTitleAscending{});
            SimplePancakeSort(pancake_items, ProductByTitleAscending{});
        }
        PrintProductList("Smoothsort by " + label, smooth_items);
        PrintProductList("Simple pancake sort by " + label, pancake_items);
        return;
    }
}

static void HandleCustomProductsMenu() {
    while (true) {
        std::cout << "\n";
        PrintHeader("Custom Objects: ProductItem");
        PrintRow(" 1 - Manual input (SKU, Title, Price, Rating)");
        PrintRow(" 2 - Random generation");
        PrintRow(" 0 - Back");
        PrintDivider();
        int mode = ReadIntPrompt("Selected: ");
        if (mode == 0)
            return;
        
        if (mode == 1) {
            std::vector<ProductItem> items = ReadManualProducts();
            SortAndPrintProducts(items);
        } else if (mode == 2) {
            std::size_t count = ReadCountInRange("How many random products (2..20): ", kMinInputElements, static_cast<std::size_t>(kMaxProductCount));
            SortAndPrintProducts(GenerateRandomProducts(count));
        } else
            std::cout << "Invalid choice. Please enter 0, 1, or 2.\n";
    }
}

static void RunSortingMenu() {
    while (true) {
        std::cout << "\n";
        PrintHeader("Task 1: Smoothsort & Simple Pancake Sort");
        PrintRow(" 1 - Sort std::vector");
        PrintRow(" 2 - Sort raw C-style array");
        PrintRow(" 3 - Sort custom objects (ProductItem)");
        PrintRow(" 0 - Back to Main Menu");
        PrintDivider();
        int choice = ReadIntPrompt("Selected: ");
        if (choice == 0)
            return;
        
        if (choice == 1)
            HandleSequenceMenu(true);
        else if (choice == 2)
            HandleSequenceMenu(false);
        else if (choice == 3)
            HandleCustomProductsMenu();
        else
            std::cout << "Invalid choice. Please try again.\n";
    }
}

static void PrintMainMenu() {
    std::cout << "\n";
    PrintHeader("Lab 4");
    PrintRow(" 1 - Task 1: Sorting (Smoothsort & Pancake Sort)");
    PrintRow(" 2 - Task 2: Undirected Wirth Graph");
    PrintRow(" 0 - Exit");
    PrintDivider();
}

int main() {
    while (true) {
        PrintMainMenu();
        if (std::cin.eof())
            return 0;
        
        int choice = ReadIntPrompt("Selected: ");
        if (choice == 0)
            return 0;
        
        if (choice == 1)
            RunSortingMenu();
        else if (choice == 2)
            std::cout << "Graph container will be integrated soon.\n";
        else
            std::cout << "Invalid selection. Please enter 0, 1 or 2.\n";
    }
}