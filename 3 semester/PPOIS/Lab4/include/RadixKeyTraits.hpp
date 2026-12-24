#ifndef LAB4_RADIX_KEY_TRAITS_HPP
#define LAB4_RADIX_KEY_TRAITS_HPP

#include <string>
#include <type_traits>

namespace lab4 {

/**
 * @brief Trait for extracting a radix-sortable key from a value of type T.
 *
 * Specialize this struct for user-defined types to enable lab4::lsd_radix_sort
 * with the default key extractor.
 */
template <typename T, typename Enable = void>
struct RadixKeyTraits;

/**
 * @brief Default specialization for arithmetic types and std::string.
 */
template <typename T>
struct RadixKeyTraits<
    T,
    std::enable_if_t<std::is_arithmetic_v<T> || std::is_same_v<T, std::string>>> {
    static const T& extract(const T& value) noexcept {
        return value;
    }
};

/**
 * @brief Default key extractor functor delegating to RadixKeyTraits.
 */
struct DefaultRadixKey {
    template <typename T>
    decltype(auto) operator()(const T& value) const {
        return RadixKeyTraits<std::decay_t<T>>::extract(value);
    }
};

} // namespace lab4

#endif // LAB4_RADIX_KEY_TRAITS_HPP
