#ifndef LAB4_LSD_RADIX_SORT_HPP
#define LAB4_LSD_RADIX_SORT_HPP

#include "RadixKeyTraits.hpp"

#include <array>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iterator>
#include <limits>
#include <numeric>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace lab4 {

namespace radix_detail {

template <typename T>
inline constexpr bool is_radix_extractor_v =
    !std::is_integral_v<std::decay_t<T>> &&
    !(std::is_pointer_v<std::decay_t<T>> &&
      !std::is_function_v<std::remove_pointer_t<std::decay_t<T>>>);

template <typename>
inline constexpr bool always_false_v = false;

/**
 * @brief Order-preserving bijective encoding of arithmetic keys into unsigned integers.
 *
 * - bool -> uint8_t (0 or 1), avoiding std::make_unsigned_t<bool>.
 * - unsigned integers -> unchanged.
 * - signed integers -> cast to unsigned + XOR sign bit (handles INT_MIN/LLONG_MIN safely).
 * - IEEE-754 float/double -> canonicalize -0.0 to +0.0, invert all bits if negative,
 *   invert sign bit if non-negative.
 */
template <typename Key>
auto encode_numeric_key(Key value) noexcept {
    if constexpr (std::is_same_v<Key, bool>) {
        return static_cast<std::uint8_t>(value ? 1U : 0U);
    } else if constexpr (std::is_integral_v<Key>) {
        using Unsigned = std::make_unsigned_t<Key>;
        if constexpr (std::is_signed_v<Key>) {
            constexpr std::size_t kBits =
                sizeof(Unsigned) * static_cast<std::size_t>(CHAR_BIT);
            const Unsigned sign_bit = static_cast<Unsigned>(Unsigned{1} << (kBits - 1U));
            return static_cast<Unsigned>(static_cast<Unsigned>(value) ^ sign_bit);
        } else {
            return static_cast<Unsigned>(value);
        }
    } else if constexpr (std::is_same_v<Key, float>) {
        static_assert(std::numeric_limits<float>::is_iec559 &&
                          sizeof(float) == sizeof(std::uint32_t),
                      "lab4::lsd_radix_sort requires IEEE-754 32-bit float");
        std::uint32_t bits = 0U;
        std::memcpy(&bits, &value, sizeof(bits));
        constexpr std::uint32_t kSignBit = std::uint32_t{1} << 31U;
        if (bits == kSignBit) {
            bits = 0U;
        }
        if ((bits & kSignBit) != 0U) {
            return static_cast<std::uint32_t>(~bits);
        }
        return static_cast<std::uint32_t>(bits ^ kSignBit);
    } else {
        static_assert(std::is_same_v<Key, double>,
                      "lab4::lsd_radix_sort supports float and double floating-point keys");
        static_assert(std::numeric_limits<double>::is_iec559 &&
                          sizeof(double) == sizeof(std::uint64_t),
                      "lab4::lsd_radix_sort requires IEEE-754 64-bit double");
        std::uint64_t bits = 0U;
        std::memcpy(&bits, &value, sizeof(bits));
        constexpr std::uint64_t kSignBit = std::uint64_t{1} << 63U;
        if (bits == kSignBit) {
            bits = 0U;
        }
        if ((bits & kSignBit) != 0U) {
            return static_cast<std::uint64_t>(~bits);
        }
        return static_cast<std::uint64_t>(bits ^ kSignBit);
    }
}

/**
 * @brief Applies an index permutation in-place via cycle decomposition.
 *
 * After execution, element at position i becomes the original element at order[i].
 */
template <typename RandomIt>
void apply_permutation(RandomIt first, std::vector<std::size_t>& order) {
    using ValueType = typename std::iterator_traits<RandomIt>::value_type;
    using DifferenceType = typename std::iterator_traits<RandomIt>::difference_type;

    const std::size_t count = order.size();
    for (std::size_t i = 0U; i < count; ++i) {
        if (order[i] == i) {
            continue;
        }
        ValueType temp(std::move(*(first + static_cast<DifferenceType>(i))));
        std::size_t current = i;
        while (order[current] != i) {
            const std::size_t next = order[current];
            *(first + static_cast<DifferenceType>(current)) =
                std::move(*(first + static_cast<DifferenceType>(next)));
            order[current] = current;
            current = next;
        }
        *(first + static_cast<DifferenceType>(current)) = std::move(temp);
        order[current] = current;
    }
}

/**
 * @brief Stable 8-bit LSD radix sort for numeric keys using an index array.
 */
template <typename KeyType, typename RandomIt, typename KeyExtractor>
void lsd_radix_sort_numeric(RandomIt first, std::size_t count, KeyExtractor& key_extractor) {
    static_assert(CHAR_BIT == 8, "lab4::lsd_radix_sort requires 8-bit bytes");

    using ValueType = typename std::iterator_traits<RandomIt>::value_type;
    using DifferenceType = typename std::iterator_traits<RandomIt>::difference_type;
    using UnsignedKey = decltype(encode_numeric_key(std::declval<KeyType>()));

    std::vector<UnsignedKey> keys;
    keys.reserve(count);
    for (std::size_t i = 0U; i < count; ++i) {
        const ValueType& element = *(first + static_cast<DifferenceType>(i));
        keys.push_back(encode_numeric_key(static_cast<KeyType>(key_extractor(element))));
    }

    std::vector<std::size_t> order(count);
    std::iota(order.begin(), order.end(), std::size_t{0});
    std::vector<std::size_t> buffer(count);

    constexpr std::size_t kBuckets = 256U;
    constexpr std::size_t kPasses = sizeof(UnsignedKey);
    std::array<std::size_t, kBuckets> counts{};

    for (std::size_t pass = 0U; pass < kPasses; ++pass) {
        const unsigned shift = static_cast<unsigned>(pass * 8U);
        counts.fill(0U);

        for (std::size_t idx : order) {
            const std::size_t digit =
                static_cast<std::size_t>((keys[idx] >> shift) & UnsignedKey{0xFFU});
            ++counts[digit];
        }

        std::size_t offset = 0U;
        bool all_in_one_bucket = false;
        for (std::size_t b = 0U; b < kBuckets; ++b) {
            const std::size_t bucket_count = counts[b];
            if (bucket_count == count) {
                all_in_one_bucket = true;
                break;
            }
            counts[b] = offset;
            offset += bucket_count;
        }
        if (all_in_one_bucket) {
            continue;
        }

        for (std::size_t idx : order) {
            const std::size_t digit =
                static_cast<std::size_t>((keys[idx] >> shift) & UnsignedKey{0xFFU});
            buffer[counts[digit]++] = idx;
        }

        order.swap(buffer);
    }

    apply_permutation(first, order);
}

/**
 * @brief Stable 257-bucket LSD radix sort for variable-length std::string keys.
 *
 * Bucket 0 represents end-of-string; buckets 1..256 map unsigned byte values 0..255,
 * preserving exact lexicographical ordering of std::string::operator< (including
 * embedded null characters and UTF-8 byte sequences).
 */
template <typename RandomIt, typename KeyExtractor>
void lsd_radix_sort_strings(RandomIt first, std::size_t count, KeyExtractor& key_extractor) {
    using ValueType = typename std::iterator_traits<RandomIt>::value_type;
    using DifferenceType = typename std::iterator_traits<RandomIt>::difference_type;

    std::vector<std::string> keys;
    keys.reserve(count);
    std::size_t max_len = 0U;
    for (std::size_t i = 0U; i < count; ++i) {
        const ValueType& element = *(first + static_cast<DifferenceType>(i));
        keys.emplace_back(key_extractor(element));
        if (keys.back().size() > max_len) {
            max_len = keys.back().size();
        }
    }

    if (max_len == 0U) {
        return;
    }

    std::vector<std::size_t> order(count);
    std::iota(order.begin(), order.end(), std::size_t{0});
    std::vector<std::size_t> buffer(count);

    constexpr std::size_t kBuckets = 257U;
    std::array<std::size_t, kBuckets> counts{};

    for (std::size_t pos = max_len; pos > 0U; --pos) {
        const std::size_t char_idx = pos - 1U;
        counts.fill(0U);

        for (std::size_t idx : order) {
            const std::string& key = keys[idx];
            const std::size_t bucket =
                (char_idx < key.size())
                    ? (static_cast<std::size_t>(static_cast<unsigned char>(key[char_idx])) + 1U)
                    : 0U;
            ++counts[bucket];
        }

        std::size_t offset = 0U;
        for (std::size_t b = 0U; b < kBuckets; ++b) {
            const std::size_t bucket_count = counts[b];
            counts[b] = offset;
            offset += bucket_count;
        }

        for (std::size_t idx : order) {
            const std::string& key = keys[idx];
            const std::size_t bucket =
                (char_idx < key.size())
                    ? (static_cast<std::size_t>(static_cast<unsigned char>(key[char_idx])) + 1U)
                    : 0U;
            buffer[counts[bucket]++] = idx;
        }

        order.swap(buffer);
    }

    apply_permutation(first, order);
}

} // namespace radix_detail

/**
 * @brief Stable LSD radix sort over random-access range [first, last).
 */
template <typename RandomIt,
          typename KeyExtractor = DefaultRadixKey,
          std::enable_if_t<radix_detail::is_radix_extractor_v<KeyExtractor>, int> = 0>
void lsd_radix_sort(RandomIt first, RandomIt last, KeyExtractor key_extractor = KeyExtractor{}) {
    using Category = typename std::iterator_traits<RandomIt>::iterator_category;
    static_assert(std::is_base_of_v<std::random_access_iterator_tag, Category>,
                  "lab4::lsd_radix_sort requires RandomAccessIterator");

    using ValueType = typename std::iterator_traits<RandomIt>::value_type;
    using RawKey = decltype(key_extractor(std::declval<const ValueType&>()));
    using KeyType = std::decay_t<RawKey>;

    const auto dist = std::distance(first, last);
    if (dist <= 1) {
        return;
    }

    const auto count = static_cast<std::size_t>(dist);

    if constexpr (std::is_same_v<KeyType, std::string>) {
        radix_detail::lsd_radix_sort_strings(first, count, key_extractor);
    } else if constexpr (std::is_same_v<KeyType, bool> ||
                         std::is_integral_v<KeyType> ||
                         std::is_same_v<KeyType, float> ||
                         std::is_same_v<KeyType, double>) {
        radix_detail::lsd_radix_sort_numeric<KeyType>(first, count, key_extractor);
    } else {
        static_assert(
            radix_detail::always_false_v<KeyType>,
            "lab4::lsd_radix_sort supports bool, integral, float, double, and std::string keys");
    }
}

/**
 * @brief Stable LSD radix sort over raw array buffer [data, data + count).
 */
template <typename T,
          typename KeyExtractor = DefaultRadixKey,
          std::enable_if_t<radix_detail::is_radix_extractor_v<KeyExtractor>, int> = 0>
void lsd_radix_sort(T* data, std::size_t count, KeyExtractor key_extractor = KeyExtractor{}) {
    if (data == nullptr || count <= 1U) {
        return;
    }
    lsd_radix_sort(data, data + count, std::move(key_extractor));
}

/**
 * @brief Stable LSD radix sort over fixed-size C-style array.
 */
template <typename T,
          std::size_t N,
          typename KeyExtractor = DefaultRadixKey,
          std::enable_if_t<radix_detail::is_radix_extractor_v<KeyExtractor>, int> = 0>
void lsd_radix_sort(T (&arr)[N], KeyExtractor key_extractor = KeyExtractor{}) {
    lsd_radix_sort(arr, arr + N, std::move(key_extractor));
}

/**
 * @brief Stable LSD radix sort over std::vector.
 */
template <typename T,
          typename Alloc,
          typename KeyExtractor = DefaultRadixKey,
          std::enable_if_t<radix_detail::is_radix_extractor_v<KeyExtractor>, int> = 0>
void lsd_radix_sort(std::vector<T, Alloc>& vec, KeyExtractor key_extractor = KeyExtractor{}) {
    lsd_radix_sort(vec.begin(), vec.end(), std::move(key_extractor));
}

} // namespace lab4

#endif // LAB4_LSD_RADIX_SORT_HPP
