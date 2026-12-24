#include "Product.hpp"

#include <utility>

namespace lab4 {

Product::Product()
    : id_(0U), name_("Unnamed"), price_(0.0), quantity_(0) {}

Product::Product(std::uint32_t id, std::string name, double price, int quantity)
    : id_(id), name_(std::move(name)), price_(price), quantity_(quantity) {}

std::uint32_t Product::id() const noexcept {
    return id_;
}

const std::string& Product::name() const noexcept {
    return name_;
}

double Product::price() const noexcept {
    return price_;
}

int Product::quantity() const noexcept {
    return quantity_;
}

bool operator==(const Product& lhs, const Product& rhs) {
    return lhs.id() == rhs.id() &&
           lhs.name() == rhs.name() &&
           lhs.price() == rhs.price() &&
           lhs.quantity() == rhs.quantity();
}

bool operator!=(const Product& lhs, const Product& rhs) {
    return !(lhs == rhs);
}

bool operator<(const Product& lhs, const Product& rhs) {
    if (lhs.id() != rhs.id()) {
        return lhs.id() < rhs.id();
    }
    if (lhs.name() != rhs.name()) {
        return lhs.name() < rhs.name();
    }
    if (lhs.price() != rhs.price()) {
        return lhs.price() < rhs.price();
    }
    return lhs.quantity() < rhs.quantity();
}

bool operator<=(const Product& lhs, const Product& rhs) {
    return !(rhs < lhs);
}

bool operator>(const Product& lhs, const Product& rhs) {
    return rhs < lhs;
}

bool operator>=(const Product& lhs, const Product& rhs) {
    return !(lhs < rhs);
}

std::ostream& operator<<(std::ostream& os, const Product& product) {
    os << "Product{#" << product.id()
       << ", \"" << product.name() << "\""
       << ", " << product.price()
       << ", " << product.quantity() << '}';
    return os;
}

} // namespace lab4
