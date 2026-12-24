#ifndef LAB4_PRODUCT_HPP
#define LAB4_PRODUCT_HPP

#include "RadixKeyTraits.hpp"

#include <cstdint>
#include <ostream>
#include <string>

namespace lab4 {

/**
 * @brief Domain entity representing a store product for sorting and graph tests.
 */
class Product {
public:
    Product();
    Product(std::uint32_t id, std::string name, double price, int quantity);

    std::uint32_t id() const noexcept;
    const std::string& name() const noexcept;
    double price() const noexcept;
    int quantity() const noexcept;

private:
    std::uint32_t id_;
    std::string name_;
    double price_;
    int quantity_;
};

bool operator==(const Product& lhs, const Product& rhs);
bool operator!=(const Product& lhs, const Product& rhs);
bool operator<(const Product& lhs, const Product& rhs);
bool operator<=(const Product& lhs, const Product& rhs);
bool operator>(const Product& lhs, const Product& rhs);
bool operator>=(const Product& lhs, const Product& rhs);

std::ostream& operator<<(std::ostream& os, const Product& product);

template <>
struct RadixKeyTraits<Product, void> {
    static std::uint32_t extract(const Product& p) noexcept {
        return p.id();
    }
};

} // namespace lab4

#endif // LAB4_PRODUCT_HPP
