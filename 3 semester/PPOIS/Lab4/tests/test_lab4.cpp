#include <UnitTest++/UnitTest++.h>

#include "Sorting.hpp"
#include "UndirectedGraph.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <functional>
#include <iterator>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace {

std::uint64_t NextPseudoRandom(std::uint64_t& state) noexcept {
    state = state * 6364136223846793005ULL + 1442695040888963407ULL;
    return state;
}

template <typename T>
void CheckVectorsEqual(const std::vector<T>& expected, const std::vector<T>& actual) {
    CHECK_EQUAL(expected.size(), actual.size());
    const std::size_t limit = (std::min)(expected.size(), actual.size());
    for (std::size_t i = 0; i < limit; ++i) {
        if constexpr (std::is_same_v<T, std::int8_t> ||
                      std::is_same_v<T, std::uint8_t> ||
                      std::is_same_v<T, char>) {
            CHECK_EQUAL(static_cast<int>(expected[i]), static_cast<int>(actual[i]));
        } else {
            CHECK_EQUAL(expected[i], actual[i]);
        }
    }
}

template <typename T>
void CheckPairVectorsEqual(const std::vector<std::pair<T, T>>& expected,
                           const std::vector<std::pair<T, T>>& actual) {
    CHECK_EQUAL(expected.size(), actual.size());
    const std::size_t limit = (std::min)(expected.size(), actual.size());
    for (std::size_t i = 0; i < limit; ++i) {
        CHECK_EQUAL(expected[i].first, actual[i].first);
        CHECK_EQUAL(expected[i].second, actual[i].second);
    }
}

template <typename It>
void VerifyBidirectionalCategory() {
    using Category = typename std::iterator_traits<It>::iterator_category;
    static_assert(std::is_same_v<Category, std::bidirectional_iterator_tag>,
                  "Iterator must satisfy std::bidirectional_iterator_tag");
}

template <typename T>
void VerifyGraphTypeAliases() {
    using G = lab4::UndirectedGraph<T>;

    // 9 base container typedefs
    static_assert(std::is_same_v<typename G::value_type, T>, "value_type mismatch");
    static_assert(std::is_same_v<typename G::vertex_type, T>, "vertex_type mismatch");
    static_assert(std::is_same_v<typename G::edge_type, std::pair<T, T>>, "edge_type mismatch");
    static_assert(std::is_same_v<typename G::size_type, std::size_t>, "size_type mismatch");
    static_assert(std::is_same_v<typename G::difference_type, std::ptrdiff_t>,
                  "difference_type mismatch");
    static_assert(std::is_same_v<typename G::reference, const T&>, "reference mismatch");
    static_assert(std::is_same_v<typename G::const_reference, const T&>,
                  "const_reference mismatch");
    static_assert(std::is_same_v<typename G::pointer, const T*>, "pointer mismatch");
    static_assert(std::is_same_v<typename G::const_pointer, const T*>, "const_pointer mismatch");

    // 4 standard container iterator aliases
    VerifyBidirectionalCategory<typename G::iterator>();
    VerifyBidirectionalCategory<typename G::const_iterator>();
    VerifyBidirectionalCategory<typename G::reverse_iterator>();
    VerifyBidirectionalCategory<typename G::const_reverse_iterator>();

    // All 16 specialized iterator types (4 families x 4 variations)
    VerifyBidirectionalCategory<typename G::vertex_iterator>();
    VerifyBidirectionalCategory<typename G::const_vertex_iterator>();
    VerifyBidirectionalCategory<typename G::reverse_vertex_iterator>();
    VerifyBidirectionalCategory<typename G::const_reverse_vertex_iterator>();

    VerifyBidirectionalCategory<typename G::edge_iterator>();
    VerifyBidirectionalCategory<typename G::const_edge_iterator>();
    VerifyBidirectionalCategory<typename G::reverse_edge_iterator>();
    VerifyBidirectionalCategory<typename G::const_reverse_edge_iterator>();

    VerifyBidirectionalCategory<typename G::incident_edge_iterator>();
    VerifyBidirectionalCategory<typename G::const_incident_edge_iterator>();
    VerifyBidirectionalCategory<typename G::reverse_incident_edge_iterator>();
    VerifyBidirectionalCategory<typename G::const_reverse_incident_edge_iterator>();

    VerifyBidirectionalCategory<typename G::adjacent_vertex_iterator>();
    VerifyBidirectionalCategory<typename G::const_adjacent_vertex_iterator>();
    VerifyBidirectionalCategory<typename G::reverse_adjacent_vertex_iterator>();
    VerifyBidirectionalCategory<typename G::const_reverse_adjacent_vertex_iterator>();

    // Mutable vs const iterators are distinct, with one-way implicit conversion mutable -> const
    static_assert(!std::is_same_v<typename G::vertex_iterator, typename G::const_vertex_iterator>,
                  "vertex_iterator and const_vertex_iterator must be distinct");
    static_assert(std::is_convertible_v<typename G::vertex_iterator,
                                        typename G::const_vertex_iterator>,
                  "vertex_iterator must convert to const_vertex_iterator");
    static_assert(!std::is_convertible_v<typename G::const_vertex_iterator,
                                         typename G::vertex_iterator>,
                  "const_vertex_iterator must not convert to vertex_iterator");

    static_assert(!std::is_same_v<typename G::edge_iterator, typename G::const_edge_iterator>,
                  "edge_iterator and const_edge_iterator must be distinct");
    static_assert(std::is_convertible_v<typename G::edge_iterator,
                                        typename G::const_edge_iterator>,
                  "edge_iterator must convert to const_edge_iterator");
    static_assert(!std::is_convertible_v<typename G::const_edge_iterator,
                                         typename G::edge_iterator>,
                  "const_edge_iterator must not convert to edge_iterator");

    static_assert(!std::is_same_v<typename G::incident_edge_iterator,
                                  typename G::const_incident_edge_iterator>,
                  "incident_edge_iterator and const_incident_edge_iterator must be distinct");
    static_assert(std::is_convertible_v<typename G::incident_edge_iterator,
                                        typename G::const_incident_edge_iterator>,
                  "incident_edge_iterator must convert to const_incident_edge_iterator");
    static_assert(!std::is_convertible_v<typename G::const_incident_edge_iterator,
                                         typename G::incident_edge_iterator>,
                  "const_incident_edge_iterator must not convert to incident_edge_iterator");

    static_assert(!std::is_same_v<typename G::adjacent_vertex_iterator,
                                  typename G::const_adjacent_vertex_iterator>,
                  "adjacent_vertex_iterator and const_adjacent_vertex_iterator must be distinct");
    static_assert(std::is_convertible_v<typename G::adjacent_vertex_iterator,
                                        typename G::const_adjacent_vertex_iterator>,
                  "adjacent_vertex_iterator must convert to const_adjacent_vertex_iterator");
    static_assert(!std::is_convertible_v<typename G::const_adjacent_vertex_iterator,
                                         typename G::adjacent_vertex_iterator>,
                  "const_adjacent_vertex_iterator must not convert to adjacent_vertex_iterator");
}

template <typename ExcType, typename Fn>
void CheckThrowsWithMessage(Fn&& fn) {
    static_assert(std::is_base_of_v<lab4::GraphException, ExcType>,
                  "ExcType must derive from lab4::GraphException");
    static_assert(std::is_base_of_v<std::runtime_error, lab4::GraphException>,
                  "lab4::GraphException must derive from std::runtime_error");

    bool caughtExact = false;
    try {
        fn();
    } catch (const ExcType& ex) {
        caughtExact = true;
        CHECK(std::string(ex.what()).size() > std::size_t{0});
    } catch (...) {
        ::UnitTest::ReportFailure(__FILE__, __LINE__, "Caught unexpected exception type (exact)");
    }
    CHECK(caughtExact);

    bool caughtBase = false;
    try {
        fn();
    } catch (const lab4::GraphException& ex) {
        caughtBase = true;
        CHECK(std::string(ex.what()).size() > std::size_t{0});
    } catch (...) {
        ::UnitTest::ReportFailure(__FILE__, __LINE__, "Caught unexpected exception type (base)");
    }
    CHECK(caughtBase);

    bool caughtRuntime = false;
    try {
        fn();
    } catch (const std::runtime_error& ex) {
        caughtRuntime = true;
        CHECK(std::string(ex.what()).size() > std::size_t{0});
    } catch (...) {
        ::UnitTest::ReportFailure(__FILE__, __LINE__,
                                  "Caught unexpected exception type (runtime_error)");
    }
    CHECK(caughtRuntime);
}

template <typename It>
void CheckInvalidIteratorOperations(It beginIt, It endIt) {
    It defaultIt;
    CHECK_THROW(static_cast<void>(*defaultIt), lab4::InvalidIteratorException);
    CHECK_THROW(static_cast<void>(defaultIt.operator->()), lab4::InvalidIteratorException);
    CHECK_THROW(static_cast<void>(++defaultIt), lab4::InvalidIteratorException);
    CHECK_THROW(static_cast<void>(defaultIt++), lab4::InvalidIteratorException);
    CHECK_THROW(static_cast<void>(--defaultIt), lab4::InvalidIteratorException);
    CHECK_THROW(static_cast<void>(defaultIt--), lab4::InvalidIteratorException);

    It endCopy = endIt;
    CHECK_THROW(static_cast<void>(*endCopy), lab4::InvalidIteratorException);
    CHECK_THROW(static_cast<void>(endCopy.operator->()), lab4::InvalidIteratorException);
    CHECK_THROW(static_cast<void>(++endCopy), lab4::InvalidIteratorException);
    CHECK_THROW(static_cast<void>(endCopy++), lab4::InvalidIteratorException);

    It beginCopy = beginIt;
    CHECK_THROW(static_cast<void>(--beginCopy), lab4::InvalidIteratorException);
    CHECK_THROW(static_cast<void>(beginCopy--), lab4::InvalidIteratorException);
}

lab4::UndirectedGraph<int> MakeSampleIntGraph() {
    // Vertices: 1, 2, 3, 4, 5, 6 (6 is isolated)
    // Edges (canonical): (1,2), (1,4), (2,3), (2,4), (3,5), (4,5)
    lab4::UndirectedGraph<int> g;
    g.add_vertex(4);
    g.add_vertex(1);
    g.add_vertex(6);
    g.add_vertex(2);
    g.add_vertex(5);
    g.add_vertex(3);

    g.add_edge(4, 2);
    g.add_edge(1, 2);
    g.add_edge(5, 3);
    g.add_edge(4, 1);
    g.add_edge(2, 3);
    g.add_edge(5, 4);
    return g;
}

}  // namespace

// ============================================================================
// 1. SUITE ProductTests
// ============================================================================
SUITE(ProductTests) {

TEST(DefaultAndParameterizedConstructorsAndGetters) {
    const lab4::Product def;
    CHECK_EQUAL(std::uint32_t{0}, def.id());
    CHECK_EQUAL("Unnamed", def.name());
    CHECK_CLOSE(0.0, def.price(), 1e-9);
    CHECK_EQUAL(0, def.quantity());

    const lab4::Product laptop(101U, "Laptop", 1299.99, 7);
    CHECK_EQUAL(std::uint32_t{101}, laptop.id());
    CHECK_EQUAL("Laptop", laptop.name());
    CHECK_CLOSE(1299.99, laptop.price(), 1e-9);
    CHECK_EQUAL(7, laptop.quantity());

    const lab4::Product negativeQty(0U, "", -12.5, -3);
    CHECK_EQUAL(std::uint32_t{0}, negativeQty.id());
    CHECK_EQUAL("", negativeQty.name());
    CHECK_CLOSE(-12.5, negativeQty.price(), 1e-9);
    CHECK_EQUAL(-3, negativeQty.quantity());
}

TEST(AllSixComparisonOperatorsAllBranches) {
    const lab4::Product base(10U, "Book", 20.0, 5);
    const lab4::Product same(10U, "Book", 20.0, 5);

    // Exact equality
    CHECK(base == same);
    CHECK(!(base != same));
    CHECK(!(base < same));
    CHECK(!(same < base));
    CHECK(!(base > same));
    CHECK(!(same > base));
    CHECK(base <= same);
    CHECK(same <= base);
    CHECK(base >= same);
    CHECK(same >= base);

    // 1. Different id
    const lab4::Product higherId(20U, "Apple", 1.0, 1);
    CHECK(base != higherId);
    CHECK(!(base == higherId));
    CHECK(base < higherId);
    CHECK(!(higherId < base));
    CHECK(base <= higherId);
    CHECK(!(higherId <= base));
    CHECK(higherId > base);
    CHECK(!(base > higherId));
    CHECK(higherId >= base);
    CHECK(!(base >= higherId));

    // 2. Same id, different name
    const lab4::Product higherName(10U, "Cable", 1.0, 1);
    CHECK(base != higherName);
    CHECK(!(base == higherName));
    CHECK(base < higherName);
    CHECK(!(higherName < base));
    CHECK(base <= higherName);
    CHECK(!(higherName <= base));
    CHECK(higherName > base);
    CHECK(!(base > higherName));
    CHECK(higherName >= base);
    CHECK(!(base >= higherName));

    // 3. Same id + name, different price
    const lab4::Product higherPrice(10U, "Book", 25.5, 1);
    CHECK(base != higherPrice);
    CHECK(!(base == higherPrice));
    CHECK(base < higherPrice);
    CHECK(!(higherPrice < base));
    CHECK(base <= higherPrice);
    CHECK(!(higherPrice <= base));
    CHECK(higherPrice > base);
    CHECK(!(base > higherPrice));
    CHECK(higherPrice >= base);
    CHECK(!(base >= higherPrice));

    // 4. Same id + name + price, different quantity
    const lab4::Product higherQty(10U, "Book", 20.0, 9);
    CHECK(base != higherQty);
    CHECK(!(base == higherQty));
    CHECK(base < higherQty);
    CHECK(!(higherQty < base));
    CHECK(base <= higherQty);
    CHECK(!(higherQty <= base));
    CHECK(higherQty > base);
    CHECK(!(base > higherQty));
    CHECK(higherQty >= base);
    CHECK(!(base >= higherQty));
}

TEST(StreamOutputOperator) {
    const lab4::Product item(42U, "Keyboard", 79.5, 12);
    std::ostringstream oss;
    oss << item;
    const std::string out = oss.str();

    CHECK_EQUAL("Product{#42, \"Keyboard\", 79.5, 12}", out);
}

TEST(RadixKeyTraitsAndDefaultRadixKey) {
    const lab4::Product p(777U, "Monitor", 349.0, 4);
    CHECK_EQUAL(std::uint32_t{777}, lab4::RadixKeyTraits<lab4::Product>::extract(p));

    const lab4::DefaultRadixKey extractor{};
    CHECK_EQUAL(std::uint32_t{777}, extractor(p));
    CHECK_EQUAL(42, extractor(42));
    CHECK_CLOSE(3.14, extractor(3.14), 1e-9);
    CHECK_EQUAL("hello", extractor(std::string("hello")));
}

}  // SUITE(ProductTests)

// ============================================================================
// 2. SUITE ShellSortTests
// ============================================================================
SUITE(ShellSortTests) {

TEST(IntAllOverloadsAndEdgeCases) {
    // Empty and 1-element vectors
    std::vector<int> emptyVec;
    lab4::shell_sort(emptyVec);
    CHECK(emptyVec.empty());

    std::vector<int> singleVec{42};
    lab4::shell_sort(singleVec);
    CheckVectorsEqual(std::vector<int>{42}, singleVec);

    // nullptr and count <= 1 raw pointer overloads
    int* nullPtr = nullptr;
    lab4::shell_sort(nullPtr, std::size_t{0});
    lab4::shell_sort(nullPtr, std::size_t{10});

    int singleRaw[1] = {99};
    lab4::shell_sort(singleRaw);
    CHECK_EQUAL(99, singleRaw[0]);

    int rawBuf[3] = {5, 1, 3};
    lab4::shell_sort(rawBuf, std::size_t{0});
    CHECK_EQUAL(5, rawBuf[0]);
    lab4::shell_sort(rawBuf, std::size_t{1});
    CHECK_EQUAL(5, rawBuf[0]);

    // SFINAE check: (T*, size_t) with C-array and partial count leaves tail untouched
    int partialArr[6] = {9, 2, 7, 1, 99, -50};
    lab4::shell_sort(partialArr, std::size_t{4});
    CheckVectorsEqual(std::vector<int>{1, 2, 7, 9, 99, -50},
                      std::vector<int>(partialArr, partialArr + 6));

    // Fixed-size C-array T (&)[N]
    int cArr[8] = {5, -3, 0, 12, -3, 7, 1, -10};
    lab4::shell_sort(cArr);
    CheckVectorsEqual(std::vector<int>{-10, -3, -3, 0, 1, 5, 7, 12},
                      std::vector<int>(cArr, cArr + 8));

    // Already sorted, reverse sorted, duplicates, all equal, extreme values
    std::vector<int> alreadySorted{-100, -5, 0, 1, 2, 3, 50, 100};
    lab4::shell_sort(alreadySorted);
    CHECK(std::is_sorted(alreadySorted.begin(), alreadySorted.end()));

    std::vector<int> reversed{10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0, -1, -2};
    std::vector<int> expectedRev = reversed;
    std::sort(expectedRev.begin(), expectedRev.end());
    lab4::shell_sort(reversed);
    CheckVectorsEqual(expectedRev, reversed);

    std::vector<int> allEqual(25, 7);
    lab4::shell_sort(allEqual);
    CheckVectorsEqual(std::vector<int>(25, 7), allEqual);

    std::vector<int> extremes{(std::numeric_limits<int>::max)(),
                              0,
                              (std::numeric_limits<int>::min)(),
                              -1,
                              1,
                              (std::numeric_limits<int>::min)(),
                              (std::numeric_limits<int>::max)()};
    std::vector<int> expectedExtremes = extremes;
    std::sort(expectedExtremes.begin(), expectedExtremes.end());
    lab4::shell_sort(extremes);
    CheckVectorsEqual(expectedExtremes, extremes);

    // Subrange iterator overload + non-pointer RandomAccessIterator (std::deque)
    std::vector<int> subrange{100, 90, 8, 3, 7, 1, 5, -100, -200};
    lab4::shell_sort(subrange.begin() + 2, subrange.begin() + 7);
    CheckVectorsEqual(std::vector<int>{100, 90, 1, 3, 5, 7, 8, -100, -200}, subrange);

    std::deque<int> dq{15, -4, 8, 0, 23, -100, 4, 8};
    std::deque<int> expectedDq = dq;
    std::sort(expectedDq.begin(), expectedDq.end());
    lab4::shell_sort(dq.begin(), dq.end());
    CHECK(dq == expectedDq);
}

TEST(LargeArrayExercisesDynamicCiuraExtension) {
    // 5000 > 1750 * 9 / 4 (= 3937), guaranteeing dynamic Ciura gap extension loop execution
    constexpr std::size_t kCount = 5000;
    std::vector<int> data;
    data.reserve(kCount);
    std::uint64_t rng = 0x123456789ABCDEF0ULL;
    for (std::size_t i = 0; i < kCount; ++i) {
        const int val = static_cast<int>(NextPseudoRandom(rng) % 4001ULL) - 2000;
        data.push_back(val);
    }

    std::vector<int> expected = data;
    std::sort(expected.begin(), expected.end());

    lab4::shell_sort(data);
    CheckVectorsEqual(expected, data);
}

TEST(DoubleAndStringSorting) {
    std::vector<double> doubles{
        3.14, -2.71, 0.0, -0.0, 1e100, -1e100, 0.0001, -0.0001, 3.14,
        std::numeric_limits<double>::infinity(),
        -std::numeric_limits<double>::infinity()};
    std::vector<double> expectedDoubles = doubles;
    std::sort(expectedDoubles.begin(), expectedDoubles.end());
    lab4::shell_sort(doubles);
    CheckVectorsEqual(expectedDoubles, doubles);

    double cDoubles[5] = {2.5, -1.25, 0.0, 100.75, -1.25};
    lab4::shell_sort(cDoubles);
    CheckVectorsEqual(std::vector<double>{-1.25, -1.25, 0.0, 2.5, 100.75},
                      std::vector<double>(cDoubles, cDoubles + 5));

    std::vector<std::string> strings{
        "zebra", "", "apple", "app", "application", "Banana",
        "Яблоко", "Арбуз", "Абрикос", "Банан", "ёж", "еж", ""};
    std::vector<std::string> expectedStrings = strings;
    std::sort(expectedStrings.begin(), expectedStrings.end());
    lab4::shell_sort(strings);
    CheckVectorsEqual(expectedStrings, strings);

    std::string cStrings[4] = {"delta", "alpha", "", "charlie"};
    lab4::shell_sort(cStrings);
    CheckVectorsEqual(std::vector<std::string>{"", "alpha", "charlie", "delta"},
                      std::vector<std::string>(cStrings, cStrings + 4));
}

TEST(CustomComparatorsAndProducts) {
    // std::greater<> across all 4 overloads
    std::vector<int> v{3, 1, 4, 1, 5, 9, 2, 6};
    lab4::shell_sort(v, std::greater<>{});
    CheckVectorsEqual(std::vector<int>{9, 6, 5, 4, 3, 2, 1, 1}, v);

    int cArr[5] = {1, 5, 2, 4, 3};
    lab4::shell_sort(cArr, std::greater<>{});
    CheckVectorsEqual(std::vector<int>{5, 4, 3, 2, 1}, std::vector<int>(cArr, cArr + 5));

    int rawArr[5] = {10, 40, 20, 50, 30};
    lab4::shell_sort(rawArr, std::size_t{4}, std::greater<>{});
    CheckVectorsEqual(std::vector<int>{50, 40, 20, 10, 30},
                      std::vector<int>(rawArr, rawArr + 5));

    std::vector<int> itVec{1, 2, 3, 4, 5};
    lab4::shell_sort(itVec.begin(), itVec.end(), std::greater<>{});
    CheckVectorsEqual(std::vector<int>{5, 4, 3, 2, 1}, itVec);

    // Product default ordering (C-array & vector) vs std::sort
    std::vector<lab4::Product> products{
        lab4::Product(30U, "Mouse", 25.0, 15),
        lab4::Product(10U, "Keyboard", 75.0, 8),
        lab4::Product(20U, "Monitor", 300.0, 3),
        lab4::Product(10U, "Adapter", 15.0, 20),
        lab4::Product(10U, "Keyboard", 75.0, 2),
        lab4::Product(10U, "Keyboard", 50.0, 10)};
    std::vector<lab4::Product> expectedDefault = products;
    std::sort(expectedDefault.begin(), expectedDefault.end());

    std::vector<lab4::Product> sortedDefault = products;
    lab4::shell_sort(sortedDefault);
    CheckVectorsEqual(expectedDefault, sortedDefault);

    lab4::Product productArray[4] = {
        lab4::Product(4U, "D", 40.0, 4),
        lab4::Product(2U, "B", 20.0, 2),
        lab4::Product(3U, "C", 30.0, 3),
        lab4::Product(1U, "A", 10.0, 1)};
    lab4::shell_sort(productArray);
    CHECK_EQUAL(std::uint32_t{1}, productArray[0].id());
    CHECK_EQUAL(std::uint32_t{2}, productArray[1].id());
    CHECK_EQUAL(std::uint32_t{3}, productArray[2].id());
    CHECK_EQUAL(std::uint32_t{4}, productArray[3].id());

    // Custom lambda comparator for Product by price descending (total order via a < b tie-break)
    auto byPriceDesc = [](const lab4::Product& a, const lab4::Product& b) {
        if (a.price() != b.price()) {
            return a.price() > b.price();
        }
        return a < b;
    };
    std::vector<lab4::Product> byPrice = products;
    std::vector<lab4::Product> expectedPrice = products;
    std::sort(expectedPrice.begin(), expectedPrice.end(), byPriceDesc);
    lab4::shell_sort(byPrice, byPriceDesc);
    CheckVectorsEqual(expectedPrice, byPrice);

    // Partial-order comparator by price ascending alone (verified via is_sorted + is_permutation)
    auto byPriceOnly = [](const lab4::Product& a, const lab4::Product& b) {
        return a.price() < b.price();
    };
    std::vector<lab4::Product> byPricePartial = products;
    lab4::shell_sort(byPricePartial, byPriceOnly);
    CHECK(std::is_sorted(byPricePartial.begin(), byPricePartial.end(), byPriceOnly));
    CHECK(std::is_permutation(byPricePartial.begin(), byPricePartial.end(), products.begin(),
                              products.end()));

    // Custom lambda comparator for Product by name ascending
    auto byName = [](const lab4::Product& a, const lab4::Product& b) {
        if (a.name() != b.name()) {
            return a.name() < b.name();
        }
        return a < b;
    };
    std::vector<lab4::Product> byNameVec = products;
    std::vector<lab4::Product> expectedName = products;
    std::sort(expectedName.begin(), expectedName.end(), byName);
    lab4::shell_sort(byNameVec, byName);
    CheckVectorsEqual(expectedName, byNameVec);
}

}  // SUITE(ShellSortTests)

// ============================================================================
// 3. SUITE LsdRadixSortTests
// ============================================================================
SUITE(LsdRadixSortTests) {

TEST(UnsignedIntegerTypesAndAllOverloads) {
    // uint8_t
    std::vector<std::uint8_t> u8{255U, 0U, 128U, 1U, 127U, 42U, 0U, 255U};
    std::vector<std::uint8_t> expU8 = u8;
    std::sort(expU8.begin(), expU8.end());
    lab4::lsd_radix_sort(u8);
    CheckVectorsEqual(expU8, u8);

    // uint16_t
    std::vector<std::uint16_t> u16{65535U, 256U, 255U, 0U, 1U, 32768U, 512U, 255U};
    std::vector<std::uint16_t> expU16 = u16;
    std::sort(expU16.begin(), expU16.end());
    lab4::lsd_radix_sort(u16);
    CheckVectorsEqual(expU16, u16);

    // uint32_t (with all-in-one-bucket high bytes AND full-range values)
    std::vector<std::uint32_t> u32Small{15U, 3U, 9U, 1U, 12U, 3U};
    lab4::lsd_radix_sort(u32Small);
    CheckVectorsEqual(std::vector<std::uint32_t>{1U, 3U, 3U, 9U, 12U, 15U}, u32Small);

    std::vector<std::uint32_t> u32Full{
        (std::numeric_limits<std::uint32_t>::max)(), 0U, 0x01020304U,
        0x80000000U, 0x7FFFFFFFU, 1U, 65536U, 65535U, 0U};
    std::vector<std::uint32_t> expU32 = u32Full;
    std::sort(expU32.begin(), expU32.end());
    lab4::lsd_radix_sort(u32Full);
    CheckVectorsEqual(expU32, u32Full);

    // uint64_t
    std::vector<std::uint64_t> u64{
        (std::numeric_limits<std::uint64_t>::max)(),
        0ULL,
        1ULL,
        0x8000000000000000ULL,
        0x7FFFFFFFFFFFFFFFULL,
        0x0123456789ABCDEFULL,
        0x0000000100000000ULL,
        0ULL};
    std::vector<std::uint64_t> expU64 = u64;
    std::sort(expU64.begin(), expU64.end());
    lab4::lsd_radix_sort(u64);
    CheckVectorsEqual(expU64, u64);

    // C-array T (&)[N]
    std::uint32_t cArr[6] = {500U, 10U, 3000U, 0U, 10U, 999999U};
    lab4::lsd_radix_sort(cArr);
    CheckVectorsEqual(std::vector<std::uint32_t>{0U, 10U, 10U, 500U, 3000U, 999999U},
                      std::vector<std::uint32_t>(cArr, cArr + 6));

    // (T*, size_t) with partial prefix of C-array (verifies SFINAE!)
    std::uint32_t partial[6] = {90U, 10U, 50U, 20U, 999U, 1U};
    lab4::lsd_radix_sort(partial, std::size_t{4});
    CheckVectorsEqual(std::vector<std::uint32_t>{10U, 20U, 50U, 90U, 999U, 1U},
                      std::vector<std::uint32_t>(partial, partial + 6));

    // Random-access iterators: subrange and std::deque
    std::vector<std::uint32_t> sub{999U, 40U, 10U, 30U, 20U, 0U};
    lab4::lsd_radix_sort(sub.begin() + 1, sub.begin() + 5);
    CheckVectorsEqual(std::vector<std::uint32_t>{999U, 10U, 20U, 30U, 40U, 0U}, sub);

    std::deque<std::uint32_t> dq{100U, 5U, 500U, 0U, 50U};
    lab4::lsd_radix_sort(dq.begin(), dq.end());
    CHECK(std::is_sorted(dq.begin(), dq.end()));
}

TEST(SignedIntegerTypesBoolAndChar) {
    // int8_t
    std::vector<std::int8_t> i8{
        (std::numeric_limits<std::int8_t>::max)(),
        (std::numeric_limits<std::int8_t>::min)(),
        0, -1, 1, -42, 42, -1};
    std::vector<std::int8_t> expI8 = i8;
    std::sort(expI8.begin(), expI8.end());
    lab4::lsd_radix_sort(i8);
    CheckVectorsEqual(expI8, i8);

    // int16_t
    std::vector<std::int16_t> i16{
        (std::numeric_limits<std::int16_t>::max)(),
        (std::numeric_limits<std::int16_t>::min)(),
        -256, -255, 0, 255, 256, -1, 1};
    std::vector<std::int16_t> expI16 = i16;
    std::sort(expI16.begin(), expI16.end());
    lab4::lsd_radix_sort(i16);
    CheckVectorsEqual(expI16, i16);

    // int32_t / int
    std::vector<std::int32_t> i32{
        (std::numeric_limits<std::int32_t>::max)(),
        (std::numeric_limits<std::int32_t>::min)(),
        (std::numeric_limits<std::int32_t>::min)() + 1,
        (std::numeric_limits<std::int32_t>::max)() - 1,
        -100000, -1, 0, 1, 100000, 0, -1};
    std::vector<std::int32_t> expI32 = i32;
    std::sort(expI32.begin(), expI32.end());
    lab4::lsd_radix_sort(i32);
    CheckVectorsEqual(expI32, i32);

    std::vector<int> ints{-50, 20, -1, 0, 100, -100, 20, (std::numeric_limits<int>::min)(),
                          (std::numeric_limits<int>::max)()};
    std::vector<int> expInts = ints;
    std::sort(expInts.begin(), expInts.end());
    lab4::lsd_radix_sort(ints);
    CheckVectorsEqual(expInts, ints);

    // int64_t
    std::vector<std::int64_t> i64{
        (std::numeric_limits<std::int64_t>::max)(),
        (std::numeric_limits<std::int64_t>::min)(),
        -1LL, 0LL, 1LL, -9000000000000LL, 9000000000000LL, -1LL};
    std::vector<std::int64_t> expI64 = i64;
    std::sort(expI64.begin(), expI64.end());
    lab4::lsd_radix_sort(i64);
    CheckVectorsEqual(expI64, i64);

    // bool: C-array, std::vector<bool>, std::deque<bool>, all-false, all-true
    bool boolArr[7] = {true, false, true, true, false, false, true};
    lab4::lsd_radix_sort(boolArr);
    CHECK(!boolArr[0]);
    CHECK(!boolArr[1]);
    CHECK(!boolArr[2]);
    CHECK(boolArr[3]);
    CHECK(boolArr[4]);
    CHECK(boolArr[5]);
    CHECK(boolArr[6]);

    std::vector<bool> boolVec{true, false, true, false, false};
    lab4::lsd_radix_sort(boolVec);
    CHECK(!boolVec[0]);
    CHECK(!boolVec[1]);
    CHECK(!boolVec[2]);
    CHECK(boolVec[3]);
    CHECK(boolVec[4]);

    std::vector<bool> allFalse{false, false, false};
    lab4::lsd_radix_sort(allFalse);
    CHECK(!allFalse[0] && !allFalse[1] && !allFalse[2]);

    std::vector<bool> allTrue{true, true, true};
    lab4::lsd_radix_sort(allTrue);
    CHECK(allTrue[0] && allTrue[1] && allTrue[2]);

    std::deque<bool> boolDeque{true, false, false, true, false};
    lab4::lsd_radix_sort(boolDeque.begin(), boolDeque.end());
    CHECK(!boolDeque[0]);
    CHECK(!boolDeque[1]);
    CHECK(!boolDeque[2]);
    CHECK(boolDeque[3]);
    CHECK(boolDeque[4]);

    // char (includes negative/high-bit bytes and '\0')
    std::vector<char> chars{
        'z', 'a', 'Z', 'A', '0', '\0',
        static_cast<char>(0x7F),
        static_cast<char>(0x80),
        static_cast<char>(0xFF),
        'm', 'a'};
    std::vector<char> expChars = chars;
    std::sort(expChars.begin(), expChars.end());
    lab4::lsd_radix_sort(chars);
    CheckVectorsEqual(expChars, chars);
}

TEST(FloatingPointFloatAndDoubleIncludingSpecialValues) {
    // float
    const float fInf = std::numeric_limits<float>::infinity();
    const float fDenorm = std::numeric_limits<float>::denorm_min();
    const float fMinNorm = (std::numeric_limits<float>::min)();
    const float fMax = (std::numeric_limits<float>::max)();

    std::vector<float> floats{
        fInf, 100.5f, 1.0f, fMinNorm, fDenorm, +0.0f, -0.0f,
        -fDenorm, -fMinNorm, -1.0f, -100.5f, -fMax, fMax, -fInf, 1.0f, -1.0f};
    std::vector<float> expFloats = floats;
    std::stable_sort(expFloats.begin(), expFloats.end());
    lab4::lsd_radix_sort(floats);
    CheckVectorsEqual(expFloats, floats);

    // Check -0.0f and +0.0f stability (signbit order preserved like std::stable_sort)
    std::vector<float> floatZeros{+0.0f, -0.0f, -1.0f, +0.0f, -0.0f, 1.0f};
    std::vector<float> expFloatZeros = floatZeros;
    std::stable_sort(expFloatZeros.begin(), expFloatZeros.end());
    lab4::lsd_radix_sort(floatZeros);
    CHECK_EQUAL(expFloatZeros.size(), floatZeros.size());
    for (std::size_t i = 0; i < floatZeros.size(); ++i) {
        CHECK_EQUAL(expFloatZeros[i], floatZeros[i]);
        CHECK_EQUAL(std::signbit(expFloatZeros[i]), std::signbit(floatZeros[i]));
    }

    // double
    const double dInf = std::numeric_limits<double>::infinity();
    const double dDenorm = std::numeric_limits<double>::denorm_min();
    const double dMinNorm = (std::numeric_limits<double>::min)();
    const double dMax = (std::numeric_limits<double>::max)();

    std::vector<double> doubles{
        dInf, 42.25, 0.5, dMinNorm, dDenorm, +0.0, -0.0,
        -dDenorm, -dMinNorm, -0.5, -42.25, -dMax, dMax, -dInf, 42.25, -0.5};
    std::vector<double> expDoubles = doubles;
    std::stable_sort(expDoubles.begin(), expDoubles.end());
    lab4::lsd_radix_sort(doubles);
    CheckVectorsEqual(expDoubles, doubles);

    // Check -0.0 and +0.0 stability for double
    std::vector<double> doubleZeros{-0.0, +0.0, 2.0, -0.0, +0.0, -2.0};
    std::vector<double> expDoubleZeros = doubleZeros;
    std::stable_sort(expDoubleZeros.begin(), expDoubleZeros.end());
    lab4::lsd_radix_sort(doubleZeros);
    CHECK_EQUAL(expDoubleZeros.size(), doubleZeros.size());
    for (std::size_t i = 0; i < doubleZeros.size(); ++i) {
        CHECK_EQUAL(expDoubleZeros[i], doubleZeros[i]);
        CHECK_EQUAL(std::signbit(expDoubleZeros[i]), std::signbit(doubleZeros[i]));
    }
}

TEST(StringsVariableLengthPrefixesNullBytesUtf8AndAllEmpty) {
    // Variable lengths, prefixes, embedded '\0', UTF-8 Cyrillic, duplicates
    std::vector<std::string> strings{
        "abc",
        "ab",
        "a",
        "",
        std::string("a\0b", 3),
        std::string("a\0a", 3),
        std::string("a\0", 2),
        std::string("\0", 1),
        "ab",
        "abcd",
        "Яблоко",
        "Арбуз",
        "Абрикос",
        "Банан",
        "ёж",
        "еж",
        "Zebra",
        "alpha"};
    std::vector<std::string> expected = strings;
    std::sort(expected.begin(), expected.end());

    lab4::lsd_radix_sort(strings);
    CheckVectorsEqual(expected, strings);

    // All empty strings (covers max_len == 0 early return)
    std::vector<std::string> allEmpty{"", "", "", ""};
    lab4::lsd_radix_sort(allEmpty);
    CheckVectorsEqual(std::vector<std::string>{"", "", "", ""}, allEmpty);

    // C-array and pointer+count for std::string
    std::string cStrings[5] = {"pear", "", "apple", "app", "banana"};
    lab4::lsd_radix_sort(cStrings);
    CheckVectorsEqual(std::vector<std::string>{"", "app", "apple", "banana", "pear"},
                      std::vector<std::string>(cStrings, cStrings + 5));

    std::string rawStrings[4] = {"c", "a", "b", "0"};
    lab4::lsd_radix_sort(rawStrings, std::size_t{3});
    CheckVectorsEqual(std::vector<std::string>{"a", "b", "c", "0"},
                      std::vector<std::string>(rawStrings, rawStrings + 4));
}

TEST(ProductDefaultAndCustomExtractorsWithStabilityVerification) {
    // Default extractor (RadixKeyTraits<Product> -> id) on vector & C-array
    std::vector<lab4::Product> byId{
        lab4::Product(500U, "First500", 10.0, 1),
        lab4::Product(10U, "Item10", 20.0, 2),
        lab4::Product(500U, "Second500", 5.0, 3),
        lab4::Product(1U, "Item1", 99.0, 4),
        lab4::Product(10U, "Item10B", 1.0, 5)};
    std::vector<lab4::Product> expById = byId;
    std::stable_sort(expById.begin(), expById.end(),
                     [](const lab4::Product& a, const lab4::Product& b) {
                         return a.id() < b.id();
                     });
    lab4::lsd_radix_sort(byId);
    CheckVectorsEqual(expById, byId);

    lab4::Product arrProducts[4] = {
        lab4::Product(40U, "D", 4.0, 4),
        lab4::Product(10U, "A", 1.0, 1),
        lab4::Product(30U, "C", 3.0, 3),
        lab4::Product(20U, "B", 2.0, 2)};
    lab4::lsd_radix_sort(arrProducts);
    CHECK_EQUAL(std::uint32_t{10}, arrProducts[0].id());
    CHECK_EQUAL(std::uint32_t{20}, arrProducts[1].id());
    CHECK_EQUAL(std::uint32_t{30}, arrProducts[2].id());
    CHECK_EQUAL(std::uint32_t{40}, arrProducts[3].id());

    // Custom extractor by price (double), checking exact stability on ties
    std::vector<lab4::Product> items{
        lab4::Product(1U, "Alpha", 19.99, -10),
        lab4::Product(2U, "Beta", -5.5, 0),
        lab4::Product(3U, "Alpha", 19.99, 5),
        lab4::Product(4U, "Gamma", 0.0, -10),
        lab4::Product(5U, "Beta", -0.0, 25),
        lab4::Product(6U, "Delta", 19.99, 0),
        lab4::Product(7U, "", -5.5, -100),
        lab4::Product(8U, "Абрикос", 100.0, 5)};

    {
        auto keyPrice = [](const lab4::Product& p) { return p.price(); };
        std::vector<lab4::Product> sorted = items;
        std::vector<lab4::Product> expected = items;
        std::stable_sort(expected.begin(), expected.end(),
                         [](const lab4::Product& a, const lab4::Product& b) {
                             return a.price() < b.price();
                         });
        lab4::lsd_radix_sort(sorted, keyPrice);
        CheckVectorsEqual(expected, sorted);
    }

    // Custom extractor by quantity (signed int with negatives), checking stability
    {
        auto keyQty = [](const lab4::Product& p) { return p.quantity(); };
        std::vector<lab4::Product> sorted = items;
        std::vector<lab4::Product> expected = items;
        std::stable_sort(expected.begin(), expected.end(),
                         [](const lab4::Product& a, const lab4::Product& b) {
                             return a.quantity() < b.quantity();
                         });
        lab4::lsd_radix_sort(sorted, keyQty);
        CheckVectorsEqual(expected, sorted);
    }

    // Custom extractor by name (const std::string&), checking stability
    {
        auto keyName = [](const lab4::Product& p) -> const std::string& { return p.name(); };
        std::vector<lab4::Product> sorted = items;
        std::vector<lab4::Product> expected = items;
        std::stable_sort(expected.begin(), expected.end(),
                         [](const lab4::Product& a, const lab4::Product& b) {
                             return a.name() < b.name();
                         });
        lab4::lsd_radix_sort(sorted, keyName);
        CheckVectorsEqual(expected, sorted);
    }

    // Custom extractor by bool (in-stock flag), checking stability + C-array overload
    {
        auto keyInStock = [](const lab4::Product& p) { return p.quantity() > 0; };
        std::vector<lab4::Product> sorted = items;
        std::vector<lab4::Product> expected = items;
        std::stable_sort(expected.begin(), expected.end(),
                         [](const lab4::Product& a, const lab4::Product& b) {
                             return (a.quantity() > 0) < (b.quantity() > 0);
                         });
        lab4::lsd_radix_sort(sorted, keyInStock);
        CheckVectorsEqual(expected, sorted);

        lab4::Product smallArr[3] = {
            lab4::Product(1U, "X", 30.0, 1),
            lab4::Product(2U, "Y", 10.0, 2),
            lab4::Product(3U, "Z", 20.0, 3)};
        lab4::lsd_radix_sort(smallArr, [](const lab4::Product& p) { return p.price(); });
        CHECK_EQUAL(std::uint32_t{2}, smallArr[0].id());
        CHECK_EQUAL(std::uint32_t{3}, smallArr[1].id());
        CHECK_EQUAL(std::uint32_t{1}, smallArr[2].id());

        // Custom extractor with (T*, size_t) and (first, last) overloads
        lab4::Product rawProd[4] = {
            lab4::Product(1U, "C", 30.0, 1),
            lab4::Product(2U, "A", 10.0, 2),
            lab4::Product(3U, "B", 20.0, 3),
            lab4::Product(4U, "0", 1.0, 4)};
        lab4::lsd_radix_sort(rawProd, std::size_t{3},
                             [](const lab4::Product& p) -> const std::string& { return p.name(); });
        CHECK_EQUAL("A", rawProd[0].name());
        CHECK_EQUAL("B", rawProd[1].name());
        CHECK_EQUAL("C", rawProd[2].name());
        CHECK_EQUAL("0", rawProd[3].name());

        std::vector<lab4::Product> itProd = items;
        lab4::lsd_radix_sort(itProd.begin(), itProd.end(),
                             [](const lab4::Product& p) { return p.quantity(); });
        CHECK(std::is_sorted(itProd.begin(), itProd.end(),
                             [](const lab4::Product& a, const lab4::Product& b) {
                                 return a.quantity() < b.quantity();
                             }));
    }
}

TEST(EdgeCasesAndLargeInputs) {
    // Empty, single, nullptr
    std::vector<int> emptyVec;
    lab4::lsd_radix_sort(emptyVec);
    CHECK(emptyVec.empty());

    std::vector<int> oneVec{-7};
    lab4::lsd_radix_sort(oneVec);
    CheckVectorsEqual(std::vector<int>{-7}, oneVec);

    int* nullPtr = nullptr;
    lab4::lsd_radix_sort(nullPtr, std::size_t{0});
    lab4::lsd_radix_sort(nullPtr, std::size_t{8});

    int buf[3] = {3, 1, 2};
    lab4::lsd_radix_sort(buf, std::size_t{0});
    CHECK_EQUAL(3, buf[0]);
    lab4::lsd_radix_sort(buf, std::size_t{1});
    CHECK_EQUAL(3, buf[0]);

    // Already sorted, reverse sorted, all identical
    std::vector<int> alreadySorted{-10, -5, 0, 1, 2, 100};
    lab4::lsd_radix_sort(alreadySorted);
    CheckVectorsEqual(std::vector<int>{-10, -5, 0, 1, 2, 100}, alreadySorted);

    std::vector<int> reversed{50, 40, 30, 20, 10, 0, -10, -20};
    lab4::lsd_radix_sort(reversed);
    CheckVectorsEqual(std::vector<int>{-20, -10, 0, 10, 20, 30, 40, 50}, reversed);

    std::vector<int> identical(64, 123456);
    lab4::lsd_radix_sort(identical);
    CheckVectorsEqual(std::vector<int>(64, 123456), identical);

    // 1500+ deterministic random elements (int32_t and double)
    constexpr std::size_t kCount = 1600;
    std::vector<std::int32_t> largeInt;
    std::vector<double> largeDouble;
    largeInt.reserve(kCount);
    largeDouble.reserve(kCount);
    std::uint64_t rng = 0xCAFEBABE12345678ULL;
    for (std::size_t i = 0; i < kCount; ++i) {
        const std::uint64_t r = NextPseudoRandom(rng);
        largeInt.push_back(static_cast<std::int32_t>(r));
        largeDouble.push_back((static_cast<double>(static_cast<std::int32_t>(r)) / 1000.0));
    }

    std::vector<std::int32_t> expLargeInt = largeInt;
    std::sort(expLargeInt.begin(), expLargeInt.end());
    lab4::lsd_radix_sort(largeInt);
    CheckVectorsEqual(expLargeInt, largeInt);

    std::vector<double> expLargeDouble = largeDouble;
    std::stable_sort(expLargeDouble.begin(), expLargeDouble.end());
    lab4::lsd_radix_sort(largeDouble);
    CheckVectorsEqual(expLargeDouble, largeDouble);
}

}  // SUITE(LsdRadixSortTests)

// ============================================================================
// 4. SUITE UndirectedGraphCoreTests
// ============================================================================
SUITE(UndirectedGraphCoreTests) {

TEST(TypeAliasesAndIteratorCategoriesStaticAsserts) {
    VerifyGraphTypeAliases<int>();
    VerifyGraphTypeAliases<std::string>();
    VerifyGraphTypeAliases<lab4::Product>();

    const lab4::UndirectedGraph<int> gInt;
    const lab4::UndirectedGraph<std::string> gStr;
    const lab4::UndirectedGraph<lab4::Product> gProd;
    CHECK(gInt.empty());
    CHECK(gStr.empty());
    CHECK(gProd.empty());
}

TEST(EmptyGraphBasicOperationsAndClear) {
    lab4::UndirectedGraph<int> g;
    CHECK(g.empty());
    CHECK_EQUAL(std::size_t{0}, g.vertex_count());
    CHECK_EQUAL(std::size_t{0}, g.edge_count());
    CHECK(!g.has_vertex(1));
    CHECK(!g.contains_vertex(1));
    CHECK(!g.has_edge(1, 2));
    CHECK(!g.contains_edge(1, 2));
    CHECK(!g.has_edge(1, 1));

    // Clearing an already empty graph is a safe no-op
    g.clear();
    CHECK(g.empty());

    // Populate and query
    g.add_vertex(10);
    g.add_vertex(20);
    g.add_vertex(30);
    CHECK(!g.empty());
    CHECK_EQUAL(std::size_t{3}, g.vertex_count());
    CHECK_EQUAL(std::size_t{0}, g.edge_count());
    CHECK(g.has_vertex(10));
    CHECK(g.contains_vertex(20));
    CHECK(!g.has_vertex(99));
    CHECK(!g.contains_vertex(99));

    // Edge symmetry (u,v) == (v,u), self-loop query -> false
    g.add_edge(30, 10);
    CHECK_EQUAL(std::size_t{1}, g.edge_count());
    CHECK(g.has_edge(10, 30));
    CHECK(g.has_edge(30, 10));
    CHECK(g.contains_edge(10, 30));
    CHECK(g.contains_edge(30, 10));
    CHECK(!g.has_edge(10, 20));
    CHECK(!g.contains_edge(20, 30));
    CHECK(!g.has_edge(10, 10));
    CHECK(!g.contains_edge(10, 10));
    CHECK(!g.has_edge(10, 999));

    // Clear and re-populate
    g.clear();
    CHECK(g.empty());
    CHECK_EQUAL(std::size_t{0}, g.vertex_count());
    CHECK_EQUAL(std::size_t{0}, g.edge_count());
    CHECK(!g.has_vertex(10));
    CHECK(!g.has_edge(10, 30));

    g.add_vertex(5);
    CHECK(!g.empty());
    CHECK_EQUAL(std::size_t{1}, g.vertex_count());
}

TEST(VertexDegreeAndEdgeDegreeTopologies) {
    // 1. Isolated edge: edge_degree = 1 + 1 - 2 = 0
    {
        lab4::UndirectedGraph<int> g;
        g.add_vertex(1);
        g.add_vertex(2);
        g.add_vertex(3);  // isolated vertex
        g.add_edge(1, 2);

        CHECK_EQUAL(std::size_t{0}, g.vertex_degree(3));
        CHECK_EQUAL(std::size_t{1}, g.vertex_degree(1));
        CHECK_EQUAL(std::size_t{1}, g.vertex_degree(2));
        CHECK_EQUAL(std::size_t{0}, g.edge_degree(1, 2));
        CHECK_EQUAL(std::size_t{0}, g.edge_degree(2, 1));
    }

    // 2. Path 1 - 2 - 3: edge_degree(1,2) = 1 + 2 - 2 = 1
    {
        lab4::UndirectedGraph<int> g;
        g.add_vertex(1);
        g.add_vertex(2);
        g.add_vertex(3);
        g.add_edge(1, 2);
        g.add_edge(2, 3);

        CHECK_EQUAL(std::size_t{1}, g.edge_degree(1, 2));
        CHECK_EQUAL(std::size_t{1}, g.edge_degree(2, 1));
        CHECK_EQUAL(std::size_t{1}, g.edge_degree(2, 3));
        CHECK_EQUAL(std::size_t{1}, g.edge_degree(3, 2));
    }

    // 3. Triangle 1 - 2 - 3 - 1: every edge has edge_degree = 2 + 2 - 2 = 2
    {
        lab4::UndirectedGraph<int> g;
        g.add_vertex(1);
        g.add_vertex(2);
        g.add_vertex(3);
        g.add_edge(1, 2);
        g.add_edge(2, 3);
        g.add_edge(3, 1);

        CHECK_EQUAL(std::size_t{2}, g.edge_degree(1, 2));
        CHECK_EQUAL(std::size_t{2}, g.edge_degree(2, 3));
        CHECK_EQUAL(std::size_t{2}, g.edge_degree(1, 3));
        CHECK_EQUAL(std::size_t{2}, g.edge_degree(3, 1));
    }

    // 4. Star centered at 0 with leaves 1, 2, 3, 4: edge_degree(0, k) = 4 + 1 - 2 = 3
    {
        lab4::UndirectedGraph<int> g;
        for (int v = 0; v <= 4; ++v) {
            g.add_vertex(v);
        }
        for (int leaf = 1; leaf <= 4; ++leaf) {
            g.add_edge(0, leaf);
        }

        CHECK_EQUAL(std::size_t{4}, g.vertex_degree(0));
        for (int leaf = 1; leaf <= 4; ++leaf) {
            CHECK_EQUAL(std::size_t{1}, g.vertex_degree(leaf));
            CHECK_EQUAL(std::size_t{3}, g.edge_degree(0, leaf));
            CHECK_EQUAL(std::size_t{3}, g.edge_degree(leaf, 0));
        }
    }
}

TEST(RemoveEdgeAndRemoveVertex) {
    lab4::UndirectedGraph<int> g = MakeSampleIntGraph();
    CHECK_EQUAL(std::size_t{6}, g.vertex_count());
    CHECK_EQUAL(std::size_t{6}, g.edge_count());

    // Remove edge in canonical order (1, 2) and reversed order (4, 2)
    g.remove_edge(1, 2);
    CHECK(!g.has_edge(1, 2));
    CHECK(!g.has_edge(2, 1));
    CHECK_EQUAL(std::size_t{5}, g.edge_count());

    g.remove_edge(4, 2);
    CHECK(!g.has_edge(2, 4));
    CHECK_EQUAL(std::size_t{4}, g.edge_count());

    // Remove vertex 4 -> must also remove incident edges (1, 4) and (4, 5)
    g.remove_vertex(4);
    CHECK(!g.has_vertex(4));
    CHECK_EQUAL(std::size_t{5}, g.vertex_count());
    CHECK_EQUAL(std::size_t{2}, g.edge_count());
    CHECK(g.has_edge(2, 3));
    CHECK(g.has_edge(3, 5));
    CHECK(!g.has_edge(1, 4));
    CHECK(!g.has_edge(4, 5));

    // Remove isolated vertex 6
    g.remove_vertex(6);
    CHECK(!g.has_vertex(6));
    CHECK_EQUAL(std::size_t{4}, g.vertex_count());
    CHECK_EQUAL(std::size_t{2}, g.edge_count());
}

TEST(RuleOfFiveCopyMoveAndSelfAssignment) {
    lab4::UndirectedGraph<int> orig = MakeSampleIntGraph();

    // Copy constructor (deep copy independence)
    lab4::UndirectedGraph<int> copied(orig);
    CHECK(copied == orig);
    copied.add_vertex(99);
    copied.add_edge(1, 99);
    CHECK(copied != orig);
    CHECK(!orig.has_vertex(99));
    CHECK(!orig.has_edge(1, 99));

    // Copy assignment (overwriting non-empty + self-assignment)
    lab4::UndirectedGraph<int> copyAssigned;
    copyAssigned.add_vertex(777);
    copyAssigned = orig;
    CHECK(copyAssigned == orig);
    CHECK(!copyAssigned.has_vertex(777));

    auto& selfCopyRef = copyAssigned;
    copyAssigned = selfCopyRef;
    CHECK(copyAssigned == orig);

    // Move constructor
    lab4::UndirectedGraph<int> moveSource(orig);
    lab4::UndirectedGraph<int> moveConstructed(std::move(moveSource));
    CHECK(moveConstructed == orig);
    CHECK(moveSource.empty());
    CHECK_EQUAL(std::size_t{0}, moveSource.vertex_count());
    CHECK_EQUAL(std::size_t{0}, moveSource.edge_count());

    // Move assignment (overwriting non-empty + self-move)
    lab4::UndirectedGraph<int> moveAssigned;
    moveAssigned.add_vertex(888);
    moveAssigned = std::move(moveConstructed);
    CHECK(moveAssigned == orig);
    CHECK(moveConstructed.empty());

    auto* selfMovePtr = &moveAssigned;
    moveAssigned = std::move(*selfMovePtr);
    CHECK(moveAssigned == orig);
}

TEST(AllSixComparisonOperators) {
    // Equal empty graphs
    const lab4::UndirectedGraph<int> e1;
    const lab4::UndirectedGraph<int> e2;
    CHECK(e1 == e2);
    CHECK(!(e1 != e2));
    CHECK(e1 <= e2);
    CHECK(e1 >= e2);
    CHECK(!(e1 < e2));
    CHECK(!(e1 > e2));

    // Same graph built in completely different vertex/edge insertion orders
    lab4::UndirectedGraph<int> g1;
    g1.add_vertex(1);
    g1.add_vertex(2);
    g1.add_vertex(3);
    g1.add_edge(1, 2);
    g1.add_edge(2, 3);

    lab4::UndirectedGraph<int> g2;
    g2.add_vertex(3);
    g2.add_vertex(1);
    g2.add_vertex(2);
    g2.add_edge(3, 2);
    g2.add_edge(2, 1);

    CHECK(g1 == g2);
    CHECK(!(g1 != g2));
    CHECK(g1 <= g2);
    CHECK(g1 >= g2);
    CHECK(!(g1 < g2));
    CHECK(!(g1 > g2));

    // Different vertex sets: {1, 2, 3} < {1, 2, 4}
    lab4::UndirectedGraph<int> diffVerts;
    diffVerts.add_vertex(1);
    diffVerts.add_vertex(2);
    diffVerts.add_vertex(4);
    diffVerts.add_edge(1, 2);

    CHECK(g1 != diffVerts);
    CHECK(!(g1 == diffVerts));
    CHECK(g1 < diffVerts);
    CHECK(g1 <= diffVerts);
    CHECK(diffVerts > g1);
    CHECK(diffVerts >= g1);
    CHECK(!(diffVerts < g1));
    CHECK(!(g1 > diffVerts));

    // Same vertex sets {1, 2, 3}, different edge sets: {(1,2),(2,3)} > {(1,2)}
    lab4::UndirectedGraph<int> fewerEdges;
    fewerEdges.add_vertex(1);
    fewerEdges.add_vertex(2);
    fewerEdges.add_vertex(3);
    fewerEdges.add_edge(1, 2);

    CHECK(fewerEdges != g1);
    CHECK(!(fewerEdges == g1));
    CHECK(fewerEdges < g1);
    CHECK(fewerEdges <= g1);
    CHECK(g1 > fewerEdges);
    CHECK(g1 >= fewerEdges);
    CHECK(!(g1 < fewerEdges));
    CHECK(!(fewerEdges > g1));

    // Same vertex sets, same edge count, lexicographically larger edge {(1,3)} > {(1,2)}
    lab4::UndirectedGraph<int> largerEdge;
    largerEdge.add_vertex(1);
    largerEdge.add_vertex(2);
    largerEdge.add_vertex(3);
    largerEdge.add_edge(1, 3);

    CHECK(fewerEdges < largerEdge);
    CHECK(largerEdge > fewerEdges);
    CHECK(fewerEdges <= largerEdge);
    CHECK(largerEdge >= fewerEdges);
}

TEST(StringAndProductGraphsAndStreamOutput) {
    // Empty int graph stream output
    {
        const lab4::UndirectedGraph<int> emptyInt;
        std::ostringstream oss;
        oss << emptyInt;
        CHECK_EQUAL("UndirectedGraph(vertices=[], edges=[])", oss.str());
    }

    // Filled int graph stream output
    {
        lab4::UndirectedGraph<int> gi;
        gi.add_vertex(2);
        gi.add_vertex(1);
        gi.add_vertex(3);
        gi.add_edge(3, 1);
        gi.add_edge(2, 1);
        std::ostringstream oss;
        oss << gi;
        CHECK_EQUAL("UndirectedGraph(vertices=[1, 2, 3], edges=[(1 -- 2), (1 -- 3)])", oss.str());
    }

    // std::string graph
    {
        lab4::UndirectedGraph<std::string> gs;
        gs.add_vertex("Minsk");
        gs.add_vertex("Grodno");
        gs.add_vertex("Brest");
        gs.add_vertex("Vitebsk");
        gs.add_edge("Minsk", "Brest");
        gs.add_edge("Minsk", "Grodno");
        gs.add_edge("Brest", "Grodno");

        CHECK_EQUAL(std::size_t{4}, gs.vertex_count());
        CHECK_EQUAL(std::size_t{3}, gs.edge_count());
        CHECK(gs.has_vertex("Minsk"));
        CHECK(gs.has_edge("Grodno", "Brest"));
        CHECK_EQUAL(std::size_t{2}, gs.vertex_degree("Minsk"));
        CHECK_EQUAL(std::size_t{0}, gs.vertex_degree("Vitebsk"));
        CHECK_EQUAL(std::size_t{2}, gs.edge_degree("Minsk", "Brest"));

        std::ostringstream oss;
        oss << gs;
        const std::string out = oss.str();
        CHECK(out.find("Brest") != std::string::npos);
        CHECK(out.find("Grodno") != std::string::npos);
        CHECK(out.find("Minsk") != std::string::npos);
        CHECK(out.find("Vitebsk") != std::string::npos);
        CHECK(out.find("(Brest -- Minsk)") != std::string::npos);

        gs.remove_vertex("Grodno");
        CHECK_EQUAL(std::size_t{3}, gs.vertex_count());
        CHECK_EQUAL(std::size_t{1}, gs.edge_count());
        CHECK(gs.has_edge("Brest", "Minsk"));
    }

    // lab4::Product graph
    {
        const lab4::Product p1(1U, "CPU", 350.0, 10);
        const lab4::Product p2(2U, "Motherboard", 180.0, 12);
        const lab4::Product p3(3U, "RAM", 90.0, 25);
        const lab4::Product p4(4U, "GPU", 700.0, 4);

        lab4::UndirectedGraph<lab4::Product> gp;
        gp.add_vertex(p3);
        gp.add_vertex(p1);
        gp.add_vertex(p4);
        gp.add_vertex(p2);
        gp.add_edge(p2, p1);
        gp.add_edge(p2, p3);
        gp.add_edge(p2, p4);

        CHECK_EQUAL(std::size_t{4}, gp.vertex_count());
        CHECK_EQUAL(std::size_t{3}, gp.edge_count());
        CHECK(gp.contains_vertex(p1));
        CHECK(gp.contains_edge(p1, p2));
        CHECK_EQUAL(std::size_t{3}, gp.vertex_degree(p2));
        CHECK_EQUAL(std::size_t{2}, gp.edge_degree(p2, p4));

        // Copy and compare Product graphs
        lab4::UndirectedGraph<lab4::Product> gpCopy(gp);
        CHECK(gpCopy == gp);
        gpCopy.remove_edge(p4, p2);
        CHECK(gpCopy < gp);

        // Stream output on Product graph
        std::ostringstream oss;
        oss << gp;
        const std::string out = oss.str();
        CHECK(out.find("CPU") != std::string::npos);
        CHECK(out.find("Motherboard") != std::string::npos);
        CHECK(out.find("RAM") != std::string::npos);
        CHECK(out.find("GPU") != std::string::npos);
    }
}

}  // SUITE(UndirectedGraphCoreTests)

// ============================================================================
// 5. SUITE UndirectedGraphIteratorTests
// ============================================================================
SUITE(UndirectedGraphIteratorTests) {

TEST(AllSixteenIteratorTraversalsAndContainerAliases) {
    lab4::UndirectedGraph<int> g = MakeSampleIntGraph();
    const lab4::UndirectedGraph<int>& cg = g;

    const std::vector<int> expVertices{1, 2, 3, 4, 5, 6};
    const std::vector<int> expVerticesRev{6, 5, 4, 3, 2, 1};
    const std::vector<std::pair<int, int>> expEdges{
        {1, 2}, {1, 4}, {2, 3}, {2, 4}, {3, 5}, {4, 5}};
    const std::vector<std::pair<int, int>> expEdgesRev{
        {4, 5}, {3, 5}, {2, 4}, {2, 3}, {1, 4}, {1, 2}};

    // Vertex 4 has incident edges (1,4), (2,4), (4,5) -> non-incident edges sit before, between, after!
    const std::vector<std::pair<int, int>> expIncident4{{1, 4}, {2, 4}, {4, 5}};
    const std::vector<std::pair<int, int>> expIncident4Rev{{4, 5}, {2, 4}, {1, 4}};
    const std::vector<int> expAdj4{1, 2, 5};
    const std::vector<int> expAdj4Rev{5, 2, 1};

    // 1. Vertices: mutable, const (both cg.vertices_begin and cbegin), reverse, const_reverse
    CheckVectorsEqual(expVertices, std::vector<int>(g.vertices_begin(), g.vertices_end()));
    CheckVectorsEqual(expVertices, std::vector<int>(cg.vertices_begin(), cg.vertices_end()));
    CheckVectorsEqual(expVertices, std::vector<int>(g.vertices_cbegin(), g.vertices_cend()));
    CheckVectorsEqual(expVerticesRev, std::vector<int>(g.vertices_rbegin(), g.vertices_rend()));
    CheckVectorsEqual(expVerticesRev, std::vector<int>(cg.vertices_rbegin(), cg.vertices_rend()));
    CheckVectorsEqual(expVerticesRev, std::vector<int>(g.vertices_crbegin(), g.vertices_crend()));

    // Standard container aliases: begin/end, cbegin/cend, rbegin/rend, crbegin/crend
    CheckVectorsEqual(expVertices, std::vector<int>(g.begin(), g.end()));
    CheckVectorsEqual(expVertices, std::vector<int>(cg.begin(), cg.end()));
    CheckVectorsEqual(expVertices, std::vector<int>(g.cbegin(), g.cend()));
    CheckVectorsEqual(expVerticesRev, std::vector<int>(g.rbegin(), g.rend()));
    CheckVectorsEqual(expVerticesRev, std::vector<int>(cg.rbegin(), cg.rend()));
    CheckVectorsEqual(expVerticesRev, std::vector<int>(g.crbegin(), g.crend()));

    // 2. Edges: mutable, const, reverse, const_reverse
    CheckPairVectorsEqual(expEdges,
                          std::vector<std::pair<int, int>>(g.edges_begin(), g.edges_end()));
    CheckPairVectorsEqual(expEdges,
                          std::vector<std::pair<int, int>>(cg.edges_begin(), cg.edges_end()));
    CheckPairVectorsEqual(expEdges,
                          std::vector<std::pair<int, int>>(g.edges_cbegin(), g.edges_cend()));
    CheckPairVectorsEqual(expEdgesRev,
                          std::vector<std::pair<int, int>>(g.edges_rbegin(), g.edges_rend()));
    CheckPairVectorsEqual(expEdgesRev,
                          std::vector<std::pair<int, int>>(cg.edges_rbegin(), cg.edges_rend()));
    CheckPairVectorsEqual(expEdgesRev,
                          std::vector<std::pair<int, int>>(g.edges_crbegin(), g.edges_crend()));

    // 3. Incident edges of vertex 4: mutable, const, reverse, const_reverse
    CheckPairVectorsEqual(expIncident4,
                          std::vector<std::pair<int, int>>(g.incident_edges_begin(4),
                                                           g.incident_edges_end(4)));
    CheckPairVectorsEqual(expIncident4,
                          std::vector<std::pair<int, int>>(cg.incident_edges_begin(4),
                                                           cg.incident_edges_end(4)));
    CheckPairVectorsEqual(expIncident4,
                          std::vector<std::pair<int, int>>(g.incident_edges_cbegin(4),
                                                           g.incident_edges_cend(4)));
    CheckPairVectorsEqual(expIncident4Rev,
                          std::vector<std::pair<int, int>>(g.incident_edges_rbegin(4),
                                                           g.incident_edges_rend(4)));
    CheckPairVectorsEqual(expIncident4Rev,
                          std::vector<std::pair<int, int>>(cg.incident_edges_rbegin(4),
                                                           cg.incident_edges_rend(4)));
    CheckPairVectorsEqual(expIncident4Rev,
                          std::vector<std::pair<int, int>>(g.incident_edges_crbegin(4),
                                                           g.incident_edges_crend(4)));

    // 4. Adjacent vertices of vertex 4: mutable, const, reverse, const_reverse
    CheckVectorsEqual(expAdj4,
                      std::vector<int>(g.adjacent_vertices_begin(4), g.adjacent_vertices_end(4)));
    CheckVectorsEqual(expAdj4,
                      std::vector<int>(cg.adjacent_vertices_begin(4),
                                       cg.adjacent_vertices_end(4)));
    CheckVectorsEqual(expAdj4,
                      std::vector<int>(g.adjacent_vertices_cbegin(4),
                                       g.adjacent_vertices_cend(4)));
    CheckVectorsEqual(expAdj4Rev,
                      std::vector<int>(g.adjacent_vertices_rbegin(4),
                                       g.adjacent_vertices_rend(4)));
    CheckVectorsEqual(expAdj4Rev,
                      std::vector<int>(cg.adjacent_vertices_rbegin(4),
                                       cg.adjacent_vertices_rend(4)));
    CheckVectorsEqual(expAdj4Rev,
                      std::vector<int>(g.adjacent_vertices_crbegin(4),
                                       g.adjacent_vertices_crend(4)));

    // Vertex 2 has incident edges (1,2), (2,3), (2,4) with trailing non-incident edges (3,5),(4,5)
    // Exercises skipping trailing non-incident edges in both forward and reverse traversal!
    CheckPairVectorsEqual(
        std::vector<std::pair<int, int>>{{1, 2}, {2, 3}, {2, 4}},
        std::vector<std::pair<int, int>>(g.incident_edges_begin(2), g.incident_edges_end(2)));
    CheckPairVectorsEqual(
        std::vector<std::pair<int, int>>{{2, 4}, {2, 3}, {1, 2}},
        std::vector<std::pair<int, int>>(g.incident_edges_rbegin(2), g.incident_edges_rend(2)));
    CheckVectorsEqual(std::vector<int>{1, 3, 4},
                      std::vector<int>(g.adjacent_vertices_begin(2), g.adjacent_vertices_end(2)));
    CheckVectorsEqual(
        std::vector<int>{4, 3, 1},
        std::vector<int>(g.adjacent_vertices_rbegin(2), g.adjacent_vertices_rend(2)));

    // Cross-graph and cross-target iterator inequality checks
    lab4::UndirectedGraph<int> other = MakeSampleIntGraph();
    CHECK(g.vertices_begin() != other.vertices_begin());
    CHECK(g.edges_begin() != other.edges_begin());
    CHECK(g.incident_edges_begin(1) != other.incident_edges_begin(1));
    CHECK(g.adjacent_vertices_begin(1) != other.adjacent_vertices_begin(1));
    CHECK(g.incident_edges_begin(1) != g.incident_edges_begin(2));
    CHECK(g.adjacent_vertices_begin(1) != g.adjacent_vertices_begin(2));

    // Default-constructed iterators compare equal to each other and unequal to valid iterators
    using G = lab4::UndirectedGraph<int>;
    CHECK(G::vertex_iterator{} == G::const_vertex_iterator{});
    CHECK(G::vertex_iterator{} != g.vertices_begin());
    CHECK(G::edge_iterator{} == G::const_edge_iterator{});
    CHECK(G::edge_iterator{} != g.edges_begin());
    CHECK(G::incident_edge_iterator{} == G::const_incident_edge_iterator{});
    CHECK(G::incident_edge_iterator{} != g.incident_edges_begin(1));
    CHECK(G::adjacent_vertex_iterator{} == G::const_adjacent_vertex_iterator{});
    CHECK(G::adjacent_vertex_iterator{} != g.adjacent_vertices_begin(1));
}

TEST(BidirectionalOperatorsArrowCrossComparisonAndConversion) {
    lab4::UndirectedGraph<lab4::Product> g;
    const lab4::Product p1(1U, "A", 10.0, 1);
    const lab4::Product p2(2U, "B", 20.0, 2);
    const lab4::Product p3(3U, "C", 30.0, 3);
    const lab4::Product p4(4U, "D", 40.0, 4);
    g.add_vertex(p1);
    g.add_vertex(p2);
    g.add_vertex(p3);
    g.add_vertex(p4);
    g.add_edge(p1, p2);
    g.add_edge(p1, p3);
    g.add_edge(p2, p3);
    g.add_edge(p3, p4);

    // 1. Vertex iterator: ++it, it++, --it, it--, --end(), ->, cross-compare, conversion
    {
        auto vit = g.vertices_begin();
        CHECK_EQUAL(std::uint32_t{1}, vit->id());
        CHECK_EQUAL("A", vit->name());

        auto prev = vit++;
        CHECK_EQUAL(std::uint32_t{1}, prev->id());
        CHECK_EQUAL(std::uint32_t{2}, vit->id());

        ++vit;
        CHECK_EQUAL(std::uint32_t{3}, vit->id());

        auto beforeDec = vit--;
        CHECK_EQUAL(std::uint32_t{3}, beforeDec->id());
        CHECK_EQUAL(std::uint32_t{2}, vit->id());

        --vit;
        CHECK_EQUAL(std::uint32_t{1}, vit->id());

        // Decrement from end()
        auto fromEnd = g.vertices_end();
        --fromEnd;
        CHECK_EQUAL(std::uint32_t{4}, fromEnd->id());

        // Implicit conversion mutable -> const and cross-comparison
        lab4::UndirectedGraph<lab4::Product>::const_vertex_iterator cvit = vit;
        CHECK(vit == cvit);
        CHECK(cvit == vit);
        CHECK(!(vit != cvit));
        CHECK(!(cvit != vit));
        ++cvit;
        CHECK(vit != cvit);
        CHECK(cvit != vit);
    }

    // 2. Edge iterator: ++, --, --end(), ->first / ->second, cross-compare, conversion
    {
        auto eit = g.edges_begin();
        CHECK_EQUAL(p1, eit->first);
        CHECK_EQUAL(p2, eit->second);

        auto prev = eit++;
        CHECK_EQUAL(p2, prev->second);
        CHECK_EQUAL(p3, eit->second);

        auto beforeDec = eit--;
        CHECK_EQUAL(p3, beforeDec->second);
        CHECK_EQUAL(p2, eit->second);

        auto eEnd = g.edges_end();
        --eEnd;
        CHECK_EQUAL(p3, eEnd->first);
        CHECK_EQUAL(p4, eEnd->second);

        lab4::UndirectedGraph<lab4::Product>::const_edge_iterator ceit = eit;
        CHECK(eit == ceit);
        CHECK(ceit == eit);
        ++ceit;
        CHECK(eit != ceit);
        CHECK(ceit != eit);
    }

    // 3. Incident edge iterator on p3: incident edges are (p1,p3), (p2,p3), (p3,p4)
    {
        auto iit = g.incident_edges_begin(p3);
        CHECK_EQUAL(p1, iit->first);
        CHECK_EQUAL(p3, iit->second);

        auto prev = iit++;
        CHECK_EQUAL(p1, prev->first);
        CHECK_EQUAL(p2, iit->first);

        ++iit;
        CHECK_EQUAL(p3, iit->first);
        CHECK_EQUAL(p4, iit->second);

        auto beforeDec = iit--;
        CHECK_EQUAL(p4, beforeDec->second);
        CHECK_EQUAL(p2, iit->first);

        auto iEnd = g.incident_edges_end(p3);
        --iEnd;
        CHECK_EQUAL(p3, iEnd->first);
        CHECK_EQUAL(p4, iEnd->second);

        lab4::UndirectedGraph<lab4::Product>::const_incident_edge_iterator ciit = iit;
        CHECK(iit == ciit);
        CHECK(ciit == iit);
        ++ciit;
        CHECK(iit != ciit);
        CHECK(ciit != iit);
    }

    // 4. Adjacent vertex iterator on p3: neighbors p1, p2 (target==second), p4 (target==first)
    {
        auto ait = g.adjacent_vertices_begin(p3);
        CHECK_EQUAL(std::uint32_t{1}, ait->id());

        auto prev = ait++;
        CHECK_EQUAL(std::uint32_t{1}, prev->id());
        CHECK_EQUAL(std::uint32_t{2}, ait->id());

        ++ait;
        CHECK_EQUAL(std::uint32_t{4}, ait->id());

        auto beforeDec = ait--;
        CHECK_EQUAL(std::uint32_t{4}, beforeDec->id());
        CHECK_EQUAL(std::uint32_t{2}, ait->id());

        auto aEnd = g.adjacent_vertices_end(p3);
        --aEnd;
        CHECK_EQUAL(std::uint32_t{4}, aEnd->id());

        lab4::UndirectedGraph<lab4::Product>::const_adjacent_vertex_iterator cait = ait;
        CHECK(ait == cait);
        CHECK(cait == ait);
        ++cait;
        CHECK(ait != cait);
        CHECK(cait != ait);
    }

    // 5. std::string graph iterator traversal & operator->
    {
        lab4::UndirectedGraph<std::string> gs;
        gs.add_vertex("Alpha");
        gs.add_vertex("Beta");
        gs.add_vertex("Gamma");
        gs.add_edge("Alpha", "Beta");
        gs.add_edge("Beta", "Gamma");

        auto svit = gs.vertices_begin();
        CHECK_EQUAL(std::size_t{5}, svit->size());
        auto sait = gs.adjacent_vertices_rbegin("Beta");
        CHECK_EQUAL("Gamma", *sait);
        CHECK_EQUAL(std::size_t{5}, sait->size());
        ++sait;
        CHECK_EQUAL("Alpha", *sait);
        ++sait;
        CHECK(sait == gs.adjacent_vertices_rend("Beta"));
    }
}

TEST(IsolatedVertexAndEmptyGraphIterators) {
    // Empty graph
    lab4::UndirectedGraph<int> emptyGraph;
    const auto& cEmpty = emptyGraph;
    CHECK(emptyGraph.vertices_begin() == emptyGraph.vertices_end());
    CHECK(cEmpty.vertices_begin() == cEmpty.vertices_end());
    CHECK(emptyGraph.vertices_rbegin() == emptyGraph.vertices_rend());
    CHECK(cEmpty.vertices_crbegin() == cEmpty.vertices_crend());
    CHECK(emptyGraph.edges_begin() == emptyGraph.edges_end());
    CHECK(cEmpty.edges_begin() == cEmpty.edges_end());
    CHECK(emptyGraph.edges_rbegin() == emptyGraph.edges_rend());
    CHECK(cEmpty.edges_crbegin() == cEmpty.edges_crend());

    // Isolated vertex 6 in non-empty graph
    lab4::UndirectedGraph<int> g = MakeSampleIntGraph();
    const auto& cg = g;
    CHECK(g.incident_edges_begin(6) == g.incident_edges_end(6));
    CHECK(cg.incident_edges_begin(6) == cg.incident_edges_end(6));
    CHECK(g.incident_edges_cbegin(6) == g.incident_edges_cend(6));
    CHECK(g.incident_edges_rbegin(6) == g.incident_edges_rend(6));
    CHECK(cg.incident_edges_rbegin(6) == cg.incident_edges_rend(6));
    CHECK(g.incident_edges_crbegin(6) == g.incident_edges_crend(6));

    CHECK(g.adjacent_vertices_begin(6) == g.adjacent_vertices_end(6));
    CHECK(cg.adjacent_vertices_begin(6) == cg.adjacent_vertices_end(6));
    CHECK(g.adjacent_vertices_cbegin(6) == g.adjacent_vertices_cend(6));
    CHECK(g.adjacent_vertices_rbegin(6) == g.adjacent_vertices_rend(6));
    CHECK(cg.adjacent_vertices_rbegin(6) == cg.adjacent_vertices_rend(6));
    CHECK(g.adjacent_vertices_crbegin(6) == g.adjacent_vertices_crend(6));
}

TEST(StlAlgorithmsAndRangeBasedFor) {
    lab4::UndirectedGraph<int> g = MakeSampleIntGraph();
    const auto& cg = g;

    // Range-based for (non-const and const)
    std::vector<int> rangeMut;
    for (const int& v : g) {
        rangeMut.push_back(v);
    }
    CheckVectorsEqual(std::vector<int>{1, 2, 3, 4, 5, 6}, rangeMut);

    std::vector<int> rangeConst;
    for (const int& v : cg) {
        rangeConst.push_back(v);
    }
    CheckVectorsEqual(std::vector<int>{1, 2, 3, 4, 5, 6}, rangeConst);

    // std::distance on all 4 families
    CHECK_EQUAL(std::ptrdiff_t{6}, std::distance(g.vertices_begin(), g.vertices_end()));
    CHECK_EQUAL(std::ptrdiff_t{6}, std::distance(g.edges_begin(), g.edges_end()));
    CHECK_EQUAL(std::ptrdiff_t{3},
                std::distance(g.incident_edges_begin(4), g.incident_edges_end(4)));
    CHECK_EQUAL(std::ptrdiff_t{3},
                std::distance(g.adjacent_vertices_begin(4), g.adjacent_vertices_end(4)));

    // std::find, std::count_if, std::copy, std::for_each, std::next, std::prev
    auto foundAdj = std::find(g.adjacent_vertices_begin(4), g.adjacent_vertices_end(4), 2);
    CHECK(foundAdj != g.adjacent_vertices_end(4));
    CHECK_EQUAL(2, *foundAdj);

    auto notFoundAdj = std::find(g.adjacent_vertices_begin(4), g.adjacent_vertices_end(4), 6);
    CHECK(notFoundAdj == g.adjacent_vertices_end(4));

    const auto evenCount = std::count_if(g.vertices_cbegin(), g.vertices_cend(),
                                         [](int v) { return (v % 2) == 0; });
    CHECK_EQUAL(std::ptrdiff_t{3}, evenCount);

    std::vector<int> copiedNeighbors;
    std::copy(g.adjacent_vertices_cbegin(2), g.adjacent_vertices_cend(2),
              std::back_inserter(copiedNeighbors));
    CheckVectorsEqual(std::vector<int>{1, 3, 4}, copiedNeighbors);

    int sumVertices = 0;
    std::for_each(g.vertices_cbegin(), g.vertices_cend(),
                  [&sumVertices](int v) { sumVertices += v; });
    CHECK_EQUAL(21, sumVertices);

    CHECK_EQUAL(3, *std::next(g.vertices_begin(), 2));
    CHECK_EQUAL(6, *std::prev(g.vertices_end()));
    CHECK_EQUAL(5, *std::prev(g.adjacent_vertices_end(4)));
    CHECK_EQUAL(1, *std::next(g.adjacent_vertices_rbegin(4), 2));
}

TEST(FindAndIteratorBasedRemoval) {
    lab4::UndirectedGraph<int> g = MakeSampleIntGraph();
    const auto& cg = g;

    // find_vertex (non-const & const, found & not-found middle & not-found past-end)
    auto vit = g.find_vertex(3);
    CHECK(vit != g.vertices_end());
    CHECK_EQUAL(3, *vit);
    CHECK(g.find_vertex(99) == g.vertices_end());
    CHECK(g.find_vertex(0) == g.vertices_end());

    auto cvit = cg.find_vertex(4);
    CHECK(cvit != cg.vertices_cend());
    CHECK_EQUAL(4, *cvit);
    CHECK(cg.find_vertex(99) == cg.vertices_cend());
    CHECK(cg.find_vertex(0) == cg.vertices_cend());

    // find_edge (non-const & const, canonical, reversed, missing, self-loop, missing vertex)
    auto eit = g.find_edge(4, 2);
    CHECK(eit != g.edges_end());
    CHECK_EQUAL(2, eit->first);
    CHECK_EQUAL(4, eit->second);
    CHECK(g.find_edge(1, 3) == g.edges_end());
    CHECK(g.find_edge(1, 1) == g.edges_end());
    CHECK(g.find_edge(9, 10) == g.edges_end());

    auto ceit = cg.find_edge(5, 3);
    CHECK(ceit != cg.edges_cend());
    CHECK_EQUAL(3, ceit->first);
    CHECK_EQUAL(5, ceit->second);
    CHECK(cg.find_edge(1, 6) == cg.edges_cend());
    CHECK(cg.find_edge(2, 2) == cg.edges_cend());

    // remove_edge(edge_iterator) & erase_edge(const_edge_iterator) & erase_edge(edge_iterator)
    auto nextEdge = g.remove_edge(g.find_edge(1, 2));
    CHECK(!g.has_edge(1, 2));
    CHECK(nextEdge != g.edges_end());
    CHECK_EQUAL(1, nextEdge->first);
    CHECK_EQUAL(4, nextEdge->second);

    const lab4::UndirectedGraph<int>::const_edge_iterator constEdgePos = g.find_edge(2, 3);
    nextEdge = g.erase_edge(constEdgePos);
    CHECK(!g.has_edge(2, 3));
    CHECK(nextEdge != g.edges_end());
    CHECK_EQUAL(2, nextEdge->first);
    CHECK_EQUAL(4, nextEdge->second);

    nextEdge = g.erase_edge(g.find_edge(4, 5));
    CHECK(!g.has_edge(4, 5));
    CHECK(nextEdge == g.edges_end());

    // Loop deletion of remaining edges via returned iterator (exercising const_edge_iterator too)
    if (g.edges_cbegin() != g.edges_cend()) {
        auto afterConstRem = g.remove_edge(g.edges_cbegin());
        CHECK(afterConstRem == g.edges_begin());
    }
    for (auto it = g.edges_begin(); it != g.edges_end();) {
        it = g.remove_edge(it);
    }
    CHECK_EQUAL(std::size_t{0}, g.edge_count());

    // Rebuild and test remove_vertex / erase_vertex with mutable and const iterators
    g = MakeSampleIntGraph();
    auto nextVert = g.remove_vertex(g.find_vertex(2));
    CHECK(!g.has_vertex(2));
    CHECK(!g.has_edge(1, 2));
    CHECK(!g.has_edge(2, 3));
    CHECK(!g.has_edge(2, 4));
    CHECK(nextVert != g.vertices_end());
    CHECK_EQUAL(3, *nextVert);

    const lab4::UndirectedGraph<int>::const_vertex_iterator constVertPos = g.find_vertex(4);
    nextVert = g.erase_vertex(constVertPos);
    CHECK(!g.has_vertex(4));
    CHECK(!g.has_edge(1, 4));
    CHECK(!g.has_edge(4, 5));
    CHECK(nextVert != g.vertices_end());
    CHECK_EQUAL(5, *nextVert);

    const lab4::UndirectedGraph<int>::const_vertex_iterator constLastVert = g.find_vertex(6);
    nextVert = g.remove_vertex(constLastVert);
    CHECK(!g.has_vertex(6));
    CHECK(nextVert == g.vertices_end());

    // Also erase_vertex(mutable) and loop deletion keeping {3, 5}
    for (auto it = g.vertices_begin(); it != g.vertices_end();) {
        if (*it == 1) {
            it = g.erase_vertex(it);
        } else {
            ++it;
        }
    }
    CheckVectorsEqual(std::vector<int>{3, 5}, std::vector<int>(g.vertices_begin(), g.vertices_end()));
    CHECK_EQUAL(std::size_t{1}, g.edge_count());
    CHECK(g.has_edge(3, 5));
}

}  // SUITE(UndirectedGraphIteratorTests)

// ============================================================================
// 6. SUITE UndirectedGraphExceptionTests
// ============================================================================
SUITE(UndirectedGraphExceptionTests) {

TEST(ExceptionHierarchyDirectConstructionAndWhat) {
    static_assert(std::is_base_of_v<std::runtime_error, lab4::GraphException>,
                  "GraphException must inherit std::runtime_error");
    static_assert(std::is_base_of_v<lab4::GraphException, lab4::VertexNotFoundException>,
                  "VertexNotFoundException must inherit GraphException");
    static_assert(std::is_base_of_v<lab4::GraphException, lab4::DuplicateVertexException>,
                  "DuplicateVertexException must inherit GraphException");
    static_assert(std::is_base_of_v<lab4::GraphException, lab4::EdgeNotFoundException>,
                  "EdgeNotFoundException must inherit GraphException");
    static_assert(std::is_base_of_v<lab4::GraphException, lab4::DuplicateEdgeException>,
                  "DuplicateEdgeException must inherit GraphException");
    static_assert(std::is_base_of_v<lab4::GraphException, lab4::SelfLoopException>,
                  "SelfLoopException must inherit GraphException");
    static_assert(std::is_base_of_v<lab4::GraphException, lab4::InvalidIteratorException>,
                  "InvalidIteratorException must inherit GraphException");

    const lab4::GraphException baseEx("base error");
    CHECK_EQUAL("base error", std::string(baseEx.what()));

    CheckThrowsWithMessage<lab4::VertexNotFoundException>(
        []() { throw lab4::VertexNotFoundException("vertex missing"); });
    CheckThrowsWithMessage<lab4::DuplicateVertexException>(
        []() { throw lab4::DuplicateVertexException("vertex exists"); });
    CheckThrowsWithMessage<lab4::EdgeNotFoundException>(
        []() { throw lab4::EdgeNotFoundException("edge missing"); });
    CheckThrowsWithMessage<lab4::DuplicateEdgeException>(
        []() { throw lab4::DuplicateEdgeException("edge exists"); });
    CheckThrowsWithMessage<lab4::SelfLoopException>(
        []() { throw lab4::SelfLoopException("self loop"); });
    CheckThrowsWithMessage<lab4::InvalidIteratorException>(
        []() { throw lab4::InvalidIteratorException("invalid iterator"); });
}

TEST(DuplicateVertexAndSelfLoopAndDuplicateEdgeExceptions) {
    lab4::UndirectedGraph<int> g;
    g.add_vertex(1);
    g.add_vertex(2);
    g.add_edge(1, 2);

    // DuplicateVertexException (strong guarantee: state untouched)
    CheckThrowsWithMessage<lab4::DuplicateVertexException>([&]() { g.add_vertex(1); });
    CHECK_EQUAL(std::size_t{2}, g.vertex_count());

    // SelfLoopException
    CheckThrowsWithMessage<lab4::SelfLoopException>([&]() { g.add_edge(1, 1); });
    CHECK_EQUAL(std::size_t{1}, g.edge_count());

    // DuplicateEdgeException (both (u, v) and (v, u))
    CheckThrowsWithMessage<lab4::DuplicateEdgeException>([&]() { g.add_edge(1, 2); });
    CheckThrowsWithMessage<lab4::DuplicateEdgeException>([&]() { g.add_edge(2, 1); });
    CHECK_EQUAL(std::size_t{1}, g.edge_count());

    // Also on std::string and Product graphs
    lab4::UndirectedGraph<std::string> gs;
    gs.add_vertex("A");
    gs.add_vertex("B");
    gs.add_edge("A", "B");
    CHECK_THROW(gs.add_vertex("A"), lab4::DuplicateVertexException);
    CHECK_THROW((gs.add_edge("A", "A")), lab4::SelfLoopException);
    CHECK_THROW((gs.add_edge("B", "A")), lab4::DuplicateEdgeException);

    lab4::UndirectedGraph<lab4::Product> gp;
    const lab4::Product p1(1U, "X", 1.0, 1);
    const lab4::Product p2(2U, "Y", 2.0, 2);
    gp.add_vertex(p1);
    gp.add_vertex(p2);
    gp.add_edge(p1, p2);
    CHECK_THROW(gp.add_vertex(p1), lab4::DuplicateVertexException);
    CHECK_THROW((gp.add_edge(p1, p1)), lab4::SelfLoopException);
    CHECK_THROW((gp.add_edge(p2, p1)), lab4::DuplicateEdgeException);
}

TEST(VertexNotFoundAndEdgeNotFoundExceptions) {
    lab4::UndirectedGraph<int> g;
    g.add_vertex(1);
    g.add_vertex(3);
    g.add_vertex(5);
    g.add_edge(1, 5);
    const auto& cg = g;

    // VertexNotFoundException across query and modifier methods
    CheckThrowsWithMessage<lab4::VertexNotFoundException>(
        [&]() { static_cast<void>(g.vertex_degree(2)); });
    CheckThrowsWithMessage<lab4::VertexNotFoundException>(
        [&]() { static_cast<void>(g.vertex_degree(99)); });

    CHECK_THROW(static_cast<void>(g.edge_degree(2, 1)), lab4::VertexNotFoundException);
    CHECK_THROW(static_cast<void>(g.edge_degree(1, 2)), lab4::VertexNotFoundException);
    CHECK_THROW(static_cast<void>(g.edge_degree(8, 9)), lab4::VertexNotFoundException);

    CHECK_THROW((g.add_edge(2, 1)), lab4::VertexNotFoundException);
    CHECK_THROW((g.add_edge(1, 2)), lab4::VertexNotFoundException);
    CHECK_THROW((g.add_edge(8, 9)), lab4::VertexNotFoundException);

    CHECK_THROW(g.remove_vertex(2), lab4::VertexNotFoundException);
    CHECK_THROW(g.remove_vertex(99), lab4::VertexNotFoundException);

    CHECK_THROW((g.remove_edge(2, 1)), lab4::VertexNotFoundException);
    CHECK_THROW((g.remove_edge(1, 2)), lab4::VertexNotFoundException);
    CHECK_THROW((g.remove_edge(8, 9)), lab4::VertexNotFoundException);

    // VertexNotFoundException on ALL incident_edges_* and adjacent_vertices_* accessors
    CHECK_THROW(static_cast<void>(g.incident_edges_begin(99)), lab4::VertexNotFoundException);
    CHECK_THROW(static_cast<void>(g.incident_edges_end(99)), lab4::VertexNotFoundException);
    CHECK_THROW(static_cast<void>(cg.incident_edges_begin(99)), lab4::VertexNotFoundException);
    CHECK_THROW(static_cast<void>(cg.incident_edges_end(99)), lab4::VertexNotFoundException);
    CHECK_THROW(static_cast<void>(g.incident_edges_cbegin(99)), lab4::VertexNotFoundException);
    CHECK_THROW(static_cast<void>(g.incident_edges_cend(99)), lab4::VertexNotFoundException);
    CHECK_THROW(static_cast<void>(g.incident_edges_rbegin(99)), lab4::VertexNotFoundException);
    CHECK_THROW(static_cast<void>(g.incident_edges_rend(99)), lab4::VertexNotFoundException);
    CHECK_THROW(static_cast<void>(cg.incident_edges_rbegin(99)), lab4::VertexNotFoundException);
    CHECK_THROW(static_cast<void>(cg.incident_edges_rend(99)), lab4::VertexNotFoundException);
    CHECK_THROW(static_cast<void>(g.incident_edges_crbegin(99)), lab4::VertexNotFoundException);
    CHECK_THROW(static_cast<void>(g.incident_edges_crend(99)), lab4::VertexNotFoundException);

    CHECK_THROW(static_cast<void>(g.adjacent_vertices_begin(99)), lab4::VertexNotFoundException);
    CHECK_THROW(static_cast<void>(g.adjacent_vertices_end(99)), lab4::VertexNotFoundException);
    CHECK_THROW(static_cast<void>(cg.adjacent_vertices_begin(99)), lab4::VertexNotFoundException);
    CHECK_THROW(static_cast<void>(cg.adjacent_vertices_end(99)), lab4::VertexNotFoundException);
    CHECK_THROW(static_cast<void>(g.adjacent_vertices_cbegin(99)), lab4::VertexNotFoundException);
    CHECK_THROW(static_cast<void>(g.adjacent_vertices_cend(99)), lab4::VertexNotFoundException);
    CHECK_THROW(static_cast<void>(g.adjacent_vertices_rbegin(99)), lab4::VertexNotFoundException);
    CHECK_THROW(static_cast<void>(g.adjacent_vertices_rend(99)), lab4::VertexNotFoundException);
    CHECK_THROW(static_cast<void>(cg.adjacent_vertices_rbegin(99)), lab4::VertexNotFoundException);
    CHECK_THROW(static_cast<void>(cg.adjacent_vertices_rend(99)), lab4::VertexNotFoundException);
    CHECK_THROW(static_cast<void>(g.adjacent_vertices_crbegin(99)), lab4::VertexNotFoundException);
    CHECK_THROW(static_cast<void>(g.adjacent_vertices_crend(99)), lab4::VertexNotFoundException);

    // EdgeNotFoundException (missing edge in middle, past end, and self-loop (u, u))
    CheckThrowsWithMessage<lab4::EdgeNotFoundException>(
        [&]() { static_cast<void>(g.edge_degree(1, 3)); });
    CHECK_THROW(static_cast<void>(g.edge_degree(3, 5)), lab4::EdgeNotFoundException);
    CHECK_THROW(static_cast<void>(g.edge_degree(1, 1)), lab4::EdgeNotFoundException);

    CheckThrowsWithMessage<lab4::EdgeNotFoundException>([&]() { g.remove_edge(1, 3); });
    CHECK_THROW((g.remove_edge(3, 5)), lab4::EdgeNotFoundException);
    CHECK_THROW((g.remove_edge(1, 1)), lab4::EdgeNotFoundException);
}

TEST(InvalidIteratorExceptionsAllFourIteratorFamiliesAndCrossGraph) {
    lab4::UndirectedGraph<int> g = MakeSampleIntGraph();
    lab4::UndirectedGraph<int> other = MakeSampleIntGraph();

    // 1. Vertex iterators (mutable and const)
    CheckInvalidIteratorOperations(g.vertices_begin(), g.vertices_end());
    CheckInvalidIteratorOperations(g.vertices_cbegin(), g.vertices_cend());

    // 2. Edge iterators (mutable and const)
    CheckInvalidIteratorOperations(g.edges_begin(), g.edges_end());
    CheckInvalidIteratorOperations(g.edges_cbegin(), g.edges_cend());

    // 3. Incident edge iterators:
    //    - vertex 1 has first incident edge at edges_[0] (index_ == 0 branch)
    //    - vertex 3 has first incident edge at edges_[2] (index_ > 0 scan-back fail branch!)
    //    - vertex 6 is isolated (begin == end with index_ == edges_.size() > 0!)
    CheckInvalidIteratorOperations(g.incident_edges_begin(1), g.incident_edges_end(1));
    CheckInvalidIteratorOperations(g.incident_edges_cbegin(1), g.incident_edges_cend(1));
    CheckInvalidIteratorOperations(g.incident_edges_begin(3), g.incident_edges_end(3));
    CheckInvalidIteratorOperations(g.incident_edges_cbegin(3), g.incident_edges_cend(3));
    CheckInvalidIteratorOperations(g.incident_edges_begin(6), g.incident_edges_end(6));

    // 4. Adjacent vertex iterators (all 3 cases: index_==0, index_>0, isolated)
    CheckInvalidIteratorOperations(g.adjacent_vertices_begin(1), g.adjacent_vertices_end(1));
    CheckInvalidIteratorOperations(g.adjacent_vertices_cbegin(1), g.adjacent_vertices_cend(1));
    CheckInvalidIteratorOperations(g.adjacent_vertices_begin(3), g.adjacent_vertices_end(3));
    CheckInvalidIteratorOperations(g.adjacent_vertices_cbegin(3), g.adjacent_vertices_cend(3));
    CheckInvalidIteratorOperations(g.adjacent_vertices_begin(6), g.adjacent_vertices_end(6));

    // 5. remove_vertex / erase_vertex with invalid, end, and foreign-graph iterators
    using G = lab4::UndirectedGraph<int>;
    CheckThrowsWithMessage<lab4::InvalidIteratorException>(
        [&]() { static_cast<void>(g.remove_vertex(g.vertices_end())); });
    CHECK_THROW(static_cast<void>(g.remove_vertex(g.vertices_cend())),
                lab4::InvalidIteratorException);
    CHECK_THROW(static_cast<void>(g.erase_vertex(g.vertices_end())),
                lab4::InvalidIteratorException);
    CHECK_THROW(static_cast<void>(g.erase_vertex(g.vertices_cend())),
                lab4::InvalidIteratorException);
    CHECK_THROW(static_cast<void>(g.remove_vertex(G::vertex_iterator{})),
                lab4::InvalidIteratorException);
    CHECK_THROW(static_cast<void>(g.remove_vertex(G::const_vertex_iterator{})),
                lab4::InvalidIteratorException);
    CheckThrowsWithMessage<lab4::InvalidIteratorException>(
        [&]() { static_cast<void>(g.remove_vertex(other.vertices_begin())); });
    CHECK_THROW(static_cast<void>(g.remove_vertex(other.vertices_cbegin())),
                lab4::InvalidIteratorException);
    CHECK_THROW(static_cast<void>(g.erase_vertex(other.vertices_begin())),
                lab4::InvalidIteratorException);
    CHECK_THROW(static_cast<void>(g.erase_vertex(other.vertices_cbegin())),
                lab4::InvalidIteratorException);

    // 6. remove_edge / erase_edge with invalid, end, and foreign-graph iterators
    CheckThrowsWithMessage<lab4::InvalidIteratorException>(
        [&]() { static_cast<void>(g.remove_edge(g.edges_end())); });
    CHECK_THROW(static_cast<void>(g.remove_edge(g.edges_cend())), lab4::InvalidIteratorException);
    CHECK_THROW(static_cast<void>(g.erase_edge(g.edges_end())), lab4::InvalidIteratorException);
    CHECK_THROW(static_cast<void>(g.erase_edge(g.edges_cend())), lab4::InvalidIteratorException);
    CHECK_THROW(static_cast<void>(g.remove_edge(G::edge_iterator{})),
                lab4::InvalidIteratorException);
    CHECK_THROW(static_cast<void>(g.remove_edge(G::const_edge_iterator{})),
                lab4::InvalidIteratorException);
    CheckThrowsWithMessage<lab4::InvalidIteratorException>(
        [&]() { static_cast<void>(g.remove_edge(other.edges_begin())); });
    CHECK_THROW(static_cast<void>(g.remove_edge(other.edges_cbegin())),
                lab4::InvalidIteratorException);
    CHECK_THROW(static_cast<void>(g.erase_edge(other.edges_begin())),
                lab4::InvalidIteratorException);
    CHECK_THROW(static_cast<void>(g.erase_edge(other.edges_cbegin())),
                lab4::InvalidIteratorException);

    // Verify graph remained intact after all failed removals
    CHECK(g == other);
}

}  // SUITE(UndirectedGraphExceptionTests)

int main() {
    return UnitTest::RunAllTests();
}
