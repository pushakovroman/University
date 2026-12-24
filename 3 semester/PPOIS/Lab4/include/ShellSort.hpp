#ifndef LAB4_SHELL_SORT_HPP
#define LAB4_SHELL_SORT_HPP

#include <cstddef>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
#include <utility>
#include <vector>

namespace lab4 {

namespace shell_detail {

template <typename T>
inline constexpr bool is_shell_comparator_v =
    !std::is_integral_v<std::decay_t<T>> &&
    !(std::is_pointer_v<std::decay_t<T>> &&
      !std::is_function_v<std::remove_pointer_t<std::decay_t<T>>>);

/**
 * @brief Generates Ciura gap sequence strictly less than size.
 *
 * Base sequence: 1, 4, 10, 23, 57, 132, 301, 701, 1750.
 * Extended via gap = gap * 9 / 4 for larger sequences.
 */
inline std::vector<std::size_t> generate_ciura_gaps(std::size_t size) {
    constexpr std::size_t kBaseGaps[] = {
        1U, 4U, 10U, 23U, 57U, 132U, 301U, 701U, 1750U
    };

    std::vector<std::size_t> gaps;
    gaps.reserve(16U);

    for (std::size_t gap : kBaseGaps) {
        if (gap >= size) {
            return gaps;
        }
        gaps.push_back(gap);
    }

    std::size_t next_gap = (gaps.back() * 9U) / 4U;
    while (next_gap < size) {
        gaps.push_back(next_gap);
        if (next_gap > (std::numeric_limits<std::size_t>::max)() / 9U) {
            break;
        }
        next_gap = (next_gap * 9U) / 4U;
    }

    return gaps;
}

} // namespace shell_detail

/**
 * @brief Sorts the range [first, last) using Shell sort with Ciura gaps.
 */
template <typename RandomIt,
          typename Compare = std::less<>,
          std::enable_if_t<shell_detail::is_shell_comparator_v<Compare>, int> = 0>
void shell_sort(RandomIt first, RandomIt last, Compare comp = Compare{}) {
    using Category = typename std::iterator_traits<RandomIt>::iterator_category;
    static_assert(std::is_base_of_v<std::random_access_iterator_tag, Category>,
                  "lab4::shell_sort requires RandomAccessIterator");

    const auto dist = std::distance(first, last);
    if (dist <= 1) {
        return;
    }

    using ValueType = typename std::iterator_traits<RandomIt>::value_type;
    using DifferenceType = typename std::iterator_traits<RandomIt>::difference_type;

    const auto count = static_cast<std::size_t>(dist);
    const std::vector<std::size_t> gaps = shell_detail::generate_ciura_gaps(count);

    for (auto gap_it = gaps.rbegin(); gap_it != gaps.rend(); ++gap_it) {
        const std::size_t gap = *gap_it;
        for (std::size_t i = gap; i < count; ++i) {
            const ValueType& curr = *(first + static_cast<DifferenceType>(i));
            const ValueType& prev = *(first + static_cast<DifferenceType>(i - gap));
            if (comp(curr, prev)) {
                ValueType temp(std::move(*(first + static_cast<DifferenceType>(i))));
                std::size_t j = i;
                do {
                    *(first + static_cast<DifferenceType>(j)) =
                        std::move(*(first + static_cast<DifferenceType>(j - gap)));
                    j -= gap;
                } while (j >= gap &&
                         comp(temp, static_cast<const ValueType&>(
                                        *(first + static_cast<DifferenceType>(j - gap)))));
                *(first + static_cast<DifferenceType>(j)) = std::move(temp);
            }
        }
    }
}

/**
 * @brief Sorts a raw array buffer [data, data + count) using Shell sort.
 */
template <typename T,
          typename Compare = std::less<>,
          std::enable_if_t<shell_detail::is_shell_comparator_v<Compare>, int> = 0>
void shell_sort(T* data, std::size_t count, Compare comp = Compare{}) {
    if (data == nullptr || count <= 1U) {
        return;
    }
    shell_sort(data, data + count, std::move(comp));
}

/**
 * @brief Sorts a fixed-size C-style array using Shell sort.
 */
template <typename T,
          std::size_t N,
          typename Compare = std::less<>,
          std::enable_if_t<shell_detail::is_shell_comparator_v<Compare>, int> = 0>
void shell_sort(T (&arr)[N], Compare comp = Compare{}) {
    shell_sort(arr, arr + N, std::move(comp));
}

/**
 * @brief Sorts a std::vector using Shell sort.
 */
template <typename T,
          typename Alloc,
          typename Compare = std::less<>,
          std::enable_if_t<shell_detail::is_shell_comparator_v<Compare>, int> = 0>
void shell_sort(std::vector<T, Alloc>& vec, Compare comp = Compare{}) {
    shell_sort(vec.begin(), vec.end(), std::move(comp));
}

} // namespace lab4

#endif // LAB4_SHELL_SORT_HPP
