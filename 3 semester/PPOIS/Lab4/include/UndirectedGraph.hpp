#ifndef LAB4_UNDIRECTED_GRAPH_HPP
#define LAB4_UNDIRECTED_GRAPH_HPP

#include "GraphExceptions.hpp"

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <memory>
#include <ostream>
#include <type_traits>
#include <utility>
#include <vector>

namespace lab4 {

/**
 * @brief Undirected simple graph stored via strictly ordered vertex and edge lists.
 *
 * Internal representation (strictly private):
 * - vertices_: strictly sorted std::vector<T> without duplicates (supports isolated vertices).
 * - edges_: strictly sorted std::vector<std::pair<T, T>> without duplicates or self-loops;
 *   every edge is stored in canonical form (min(u, v), max(u, v)).
 *
 * @tparam T Vertex label type supporting strict weak ordering (<) and equality (==).
 */
template <typename T>
class UndirectedGraph {
public:
    using value_type = T;
    using vertex_type = T;
    using edge_type = std::pair<T, T>;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;
    using reference = const T&;
    using const_reference = const T&;
    using pointer = const T*;
    using const_pointer = const T*;

private:
    template <bool IsConst>
    class VertexIterator {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        VertexIterator() noexcept = default;

        template <bool OtherConst, typename = std::enable_if_t<IsConst && !OtherConst>>
        VertexIterator(const VertexIterator<OtherConst>& other) noexcept
            : vertices_(other.vertices_), index_(other.index_) {}

        reference operator*() const {
            if (vertices_ == nullptr || index_ >= vertices_->size()) {
                throw InvalidIteratorException("Cannot dereference invalid or end vertex iterator.");
            }
            return (*vertices_)[index_];
        }

        pointer operator->() const {
            return std::addressof(**this);
        }

        VertexIterator& operator++() {
            if (vertices_ == nullptr || index_ >= vertices_->size()) {
                throw InvalidIteratorException("Cannot increment invalid or end vertex iterator.");
            }
            ++index_;
            return *this;
        }

        VertexIterator operator++(int) {
            VertexIterator tmp(*this);
            ++(*this);
            return tmp;
        }

        VertexIterator& operator--() {
            if (vertices_ == nullptr || index_ == 0) {
                throw InvalidIteratorException("Cannot decrement invalid or begin vertex iterator.");
            }
            --index_;
            return *this;
        }

        VertexIterator operator--(int) {
            VertexIterator tmp(*this);
            --(*this);
            return tmp;
        }

        template <bool OtherConst>
        bool operator==(const VertexIterator<OtherConst>& other) const noexcept {
            return vertices_ == other.vertices_ && index_ == other.index_;
        }

        template <bool OtherConst>
        bool operator!=(const VertexIterator<OtherConst>& other) const noexcept {
            return !(*this == other);
        }

    private:
        friend class UndirectedGraph<T>;
        friend class VertexIterator<!IsConst>;

        VertexIterator(const std::vector<T>* vertices, size_type index) noexcept
            : vertices_(vertices), index_(index) {}

        const std::vector<T>* vertices_ = nullptr;
        size_type index_ = 0;
    };

    template <bool IsConst>
    class EdgeIterator {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = edge_type;
        using difference_type = std::ptrdiff_t;
        using pointer = const edge_type*;
        using reference = const edge_type&;

        EdgeIterator() noexcept = default;

        template <bool OtherConst, typename = std::enable_if_t<IsConst && !OtherConst>>
        EdgeIterator(const EdgeIterator<OtherConst>& other) noexcept
            : edges_(other.edges_), index_(other.index_) {}

        reference operator*() const {
            if (edges_ == nullptr || index_ >= edges_->size()) {
                throw InvalidIteratorException("Cannot dereference invalid or end edge iterator.");
            }
            return (*edges_)[index_];
        }

        pointer operator->() const {
            return std::addressof(**this);
        }

        EdgeIterator& operator++() {
            if (edges_ == nullptr || index_ >= edges_->size()) {
                throw InvalidIteratorException("Cannot increment invalid or end edge iterator.");
            }
            ++index_;
            return *this;
        }

        EdgeIterator operator++(int) {
            EdgeIterator tmp(*this);
            ++(*this);
            return tmp;
        }

        EdgeIterator& operator--() {
            if (edges_ == nullptr || index_ == 0) {
                throw InvalidIteratorException("Cannot decrement invalid or begin edge iterator.");
            }
            --index_;
            return *this;
        }

        EdgeIterator operator--(int) {
            EdgeIterator tmp(*this);
            --(*this);
            return tmp;
        }

        template <bool OtherConst>
        bool operator==(const EdgeIterator<OtherConst>& other) const noexcept {
            return edges_ == other.edges_ && index_ == other.index_;
        }

        template <bool OtherConst>
        bool operator!=(const EdgeIterator<OtherConst>& other) const noexcept {
            return !(*this == other);
        }

    private:
        friend class UndirectedGraph<T>;
        friend class EdgeIterator<!IsConst>;

        EdgeIterator(const std::vector<edge_type>* edges, size_type index) noexcept
            : edges_(edges), index_(index) {}

        const std::vector<edge_type>* edges_ = nullptr;
        size_type index_ = 0;
    };

    template <bool IsConst>
    class IncidentEdgeIterator {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = edge_type;
        using difference_type = std::ptrdiff_t;
        using pointer = const edge_type*;
        using reference = const edge_type&;

        IncidentEdgeIterator() noexcept = default;

        template <bool OtherConst, typename = std::enable_if_t<IsConst && !OtherConst>>
        IncidentEdgeIterator(const IncidentEdgeIterator<OtherConst>& other) noexcept
            : edges_(other.edges_), target_(other.target_), index_(other.index_) {}

        reference operator*() const {
            if (edges_ == nullptr || index_ >= edges_->size()) {
                throw InvalidIteratorException("Cannot dereference invalid or end incident edge iterator.");
            }
            return (*edges_)[index_];
        }

        pointer operator->() const {
            return std::addressof(**this);
        }

        IncidentEdgeIterator& operator++() {
            if (edges_ == nullptr || index_ >= edges_->size()) {
                throw InvalidIteratorException("Cannot increment invalid or end incident edge iterator.");
            }
            ++index_;
            while (index_ < edges_->size() && !is_incident((*edges_)[index_])) {
                ++index_;
            }
            return *this;
        }

        IncidentEdgeIterator operator++(int) {
            IncidentEdgeIterator tmp(*this);
            ++(*this);
            return tmp;
        }

        IncidentEdgeIterator& operator--() {
            if (edges_ == nullptr || index_ == 0) {
                throw InvalidIteratorException("Cannot decrement invalid or begin incident edge iterator.");
            }
            size_type pos = index_;
            while (pos > 0) {
                --pos;
                if (is_incident((*edges_)[pos])) {
                    index_ = pos;
                    return *this;
                }
            }
            throw InvalidIteratorException("Cannot decrement incident edge iterator before begin.");
        }

        IncidentEdgeIterator operator--(int) {
            IncidentEdgeIterator tmp(*this);
            --(*this);
            return tmp;
        }

        template <bool OtherConst>
        bool operator==(const IncidentEdgeIterator<OtherConst>& other) const noexcept {
            return edges_ == other.edges_ && target_ == other.target_ && index_ == other.index_;
        }

        template <bool OtherConst>
        bool operator!=(const IncidentEdgeIterator<OtherConst>& other) const noexcept {
            return !(*this == other);
        }

    private:
        friend class UndirectedGraph<T>;
        friend class IncidentEdgeIterator<!IsConst>;

        IncidentEdgeIterator(const std::vector<edge_type>* edges, const T* target, size_type index) noexcept
            : edges_(edges), target_(target), index_(index) {}

        bool is_incident(const edge_type& edge) const {
            return edge.first == *target_ || edge.second == *target_;
        }

        const std::vector<edge_type>* edges_ = nullptr;
        const T* target_ = nullptr;
        size_type index_ = 0;
    };

    template <bool IsConst>
    class AdjacentVertexIterator {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        AdjacentVertexIterator() noexcept = default;

        template <bool OtherConst, typename = std::enable_if_t<IsConst && !OtherConst>>
        AdjacentVertexIterator(const AdjacentVertexIterator<OtherConst>& other) noexcept
            : edges_(other.edges_), target_(other.target_), index_(other.index_) {}

        reference operator*() const {
            if (edges_ == nullptr || index_ >= edges_->size()) {
                throw InvalidIteratorException("Cannot dereference invalid or end adjacent vertex iterator.");
            }
            const edge_type& edge = (*edges_)[index_];
            return (edge.first == *target_) ? edge.second : edge.first;
        }

        pointer operator->() const {
            return std::addressof(**this);
        }

        AdjacentVertexIterator& operator++() {
            if (edges_ == nullptr || index_ >= edges_->size()) {
                throw InvalidIteratorException("Cannot increment invalid or end adjacent vertex iterator.");
            }
            ++index_;
            while (index_ < edges_->size() && !is_incident((*edges_)[index_])) {
                ++index_;
            }
            return *this;
        }

        AdjacentVertexIterator operator++(int) {
            AdjacentVertexIterator tmp(*this);
            ++(*this);
            return tmp;
        }

        AdjacentVertexIterator& operator--() {
            if (edges_ == nullptr || index_ == 0) {
                throw InvalidIteratorException("Cannot decrement invalid or begin adjacent vertex iterator.");
            }
            size_type pos = index_;
            while (pos > 0) {
                --pos;
                if (is_incident((*edges_)[pos])) {
                    index_ = pos;
                    return *this;
                }
            }
            throw InvalidIteratorException("Cannot decrement adjacent vertex iterator before begin.");
        }

        AdjacentVertexIterator operator--(int) {
            AdjacentVertexIterator tmp(*this);
            --(*this);
            return tmp;
        }

        template <bool OtherConst>
        bool operator==(const AdjacentVertexIterator<OtherConst>& other) const noexcept {
            return edges_ == other.edges_ && target_ == other.target_ && index_ == other.index_;
        }

        template <bool OtherConst>
        bool operator!=(const AdjacentVertexIterator<OtherConst>& other) const noexcept {
            return !(*this == other);
        }

    private:
        friend class UndirectedGraph<T>;
        friend class AdjacentVertexIterator<!IsConst>;

        AdjacentVertexIterator(const std::vector<edge_type>* edges, const T* target, size_type index) noexcept
            : edges_(edges), target_(target), index_(index) {}

        bool is_incident(const edge_type& edge) const {
            return edge.first == *target_ || edge.second == *target_;
        }

        const std::vector<edge_type>* edges_ = nullptr;
        const T* target_ = nullptr;
        size_type index_ = 0;
    };

public:
    using vertex_iterator = VertexIterator<false>;
    using const_vertex_iterator = VertexIterator<true>;
    using reverse_vertex_iterator = std::reverse_iterator<vertex_iterator>;
    using const_reverse_vertex_iterator = std::reverse_iterator<const_vertex_iterator>;

    using iterator = vertex_iterator;
    using const_iterator = const_vertex_iterator;
    using reverse_iterator = reverse_vertex_iterator;
    using const_reverse_iterator = const_reverse_vertex_iterator;

    using edge_iterator = EdgeIterator<false>;
    using const_edge_iterator = EdgeIterator<true>;
    using reverse_edge_iterator = std::reverse_iterator<edge_iterator>;
    using const_reverse_edge_iterator = std::reverse_iterator<const_edge_iterator>;

    using incident_edge_iterator = IncidentEdgeIterator<false>;
    using const_incident_edge_iterator = IncidentEdgeIterator<true>;
    using reverse_incident_edge_iterator = std::reverse_iterator<incident_edge_iterator>;
    using const_reverse_incident_edge_iterator = std::reverse_iterator<const_incident_edge_iterator>;

    using adjacent_vertex_iterator = AdjacentVertexIterator<false>;
    using const_adjacent_vertex_iterator = AdjacentVertexIterator<true>;
    using reverse_adjacent_vertex_iterator = std::reverse_iterator<adjacent_vertex_iterator>;
    using const_reverse_adjacent_vertex_iterator = std::reverse_iterator<const_adjacent_vertex_iterator>;

    // Rule of 5
    UndirectedGraph() : vertices_(), edges_() {}

    UndirectedGraph(const UndirectedGraph& other)
        : vertices_(other.vertices_), edges_(other.edges_) {}

    UndirectedGraph(UndirectedGraph&& other) noexcept
        : vertices_(std::move(other.vertices_)), edges_(std::move(other.edges_)) {
        other.vertices_.clear();
        other.edges_.clear();
    }

    ~UndirectedGraph() = default;

    UndirectedGraph& operator=(const UndirectedGraph& other) {
        if (this != &other) {
            vertices_ = other.vertices_;
            edges_ = other.edges_;
        }
        return *this;
    }

    UndirectedGraph& operator=(UndirectedGraph&& other) noexcept {
        if (this != &other) {
            vertices_ = std::move(other.vertices_);
            edges_ = std::move(other.edges_);
            other.vertices_.clear();
            other.edges_.clear();
        }
        return *this;
    }

    // Basic state and comparisons
    bool empty() const noexcept {
        return vertices_.empty();
    }

    void clear() noexcept {
        vertices_.clear();
        edges_.clear();
    }

    bool operator==(const UndirectedGraph& other) const {
        return vertices_ == other.vertices_ && edges_ == other.edges_;
    }

    bool operator!=(const UndirectedGraph& other) const {
        return !(*this == other);
    }

    bool operator<(const UndirectedGraph& other) const {
        if (vertices_ != other.vertices_) {
            return vertices_ < other.vertices_;
        }
        return edges_ < other.edges_;
    }

    bool operator>(const UndirectedGraph& other) const {
        return other < *this;
    }

    bool operator<=(const UndirectedGraph& other) const {
        return !(other < *this);
    }

    bool operator>=(const UndirectedGraph& other) const {
        return !(*this < other);
    }

    // Queries and lookups
    bool has_vertex(const T& vertex) const {
        return std::binary_search(vertices_.cbegin(), vertices_.cend(), vertex);
    }

    bool contains_vertex(const T& vertex) const {
        return has_vertex(vertex);
    }

    bool has_edge(const T& u, const T& v) const {
        if (u == v) {
            return false;
        }
        return std::binary_search(edges_.cbegin(), edges_.cend(), make_canonical_edge(u, v));
    }

    bool contains_edge(const T& u, const T& v) const {
        return has_edge(u, v);
    }

    size_type vertex_count() const noexcept {
        return vertices_.size();
    }

    size_type edge_count() const noexcept {
        return edges_.size();
    }

    size_type vertex_degree(const T& vertex) const {
        if (!has_vertex(vertex)) {
            throw VertexNotFoundException("Cannot compute vertex degree: vertex not found.");
        }
        size_type degree = 0;
        for (const edge_type& edge : edges_) {
            if (edge.first == vertex || edge.second == vertex) {
                ++degree;
            }
        }
        return degree;
    }

    /**
     * @brief Returns the degree of edge {u, v}.
     *
     * The degree of an undirected edge {u, v} is the number of edges adjacent
     * to it (sharing an endpoint, excluding {u, v} itself):
     *     edge_degree(u, v) = vertex_degree(u) + vertex_degree(v) - 2
     */
    size_type edge_degree(const T& u, const T& v) const {
        if (!has_vertex(u) || !has_vertex(v)) {
            throw VertexNotFoundException("Cannot compute edge degree: vertex not found.");
        }
        if (!has_edge(u, v)) {
            throw EdgeNotFoundException("Cannot compute edge degree: edge not found.");
        }
        return vertex_degree(u) + vertex_degree(v) - 2;
    }

    vertex_iterator find_vertex(const T& vertex) {
        auto it = std::lower_bound(vertices_.begin(), vertices_.end(), vertex);
        if (it != vertices_.end() && *it == vertex) {
            return vertex_iterator(&vertices_, static_cast<size_type>(it - vertices_.begin()));
        }
        return vertices_end();
    }

    const_vertex_iterator find_vertex(const T& vertex) const {
        auto it = std::lower_bound(vertices_.cbegin(), vertices_.cend(), vertex);
        if (it != vertices_.cend() && *it == vertex) {
            return const_vertex_iterator(&vertices_, static_cast<size_type>(it - vertices_.cbegin()));
        }
        return vertices_cend();
    }

    edge_iterator find_edge(const T& u, const T& v) {
        if (u == v) {
            return edges_end();
        }
        const edge_type target = make_canonical_edge(u, v);
        auto it = std::lower_bound(edges_.begin(), edges_.end(), target);
        if (it != edges_.end() && *it == target) {
            return edge_iterator(&edges_, static_cast<size_type>(it - edges_.begin()));
        }
        return edges_end();
    }

    const_edge_iterator find_edge(const T& u, const T& v) const {
        if (u == v) {
            return edges_cend();
        }
        const edge_type target = make_canonical_edge(u, v);
        auto it = std::lower_bound(edges_.cbegin(), edges_.cend(), target);
        if (it != edges_.cend() && *it == target) {
            return const_edge_iterator(&edges_, static_cast<size_type>(it - edges_.cbegin()));
        }
        return edges_cend();
    }

    // Modifiers
    void add_vertex(const T& vertex) {
        auto it = std::lower_bound(vertices_.begin(), vertices_.end(), vertex);
        if (it != vertices_.end() && *it == vertex) {
            throw DuplicateVertexException("Cannot add vertex: vertex already exists.");
        }
        vertices_.insert(it, vertex);
    }

    void add_edge(const T& u, const T& v) {
        if (u == v) {
            throw SelfLoopException("Cannot add edge: self-loops are not allowed.");
        }
        if (!has_vertex(u) || !has_vertex(v)) {
            throw VertexNotFoundException("Cannot add edge: one or both vertices not found.");
        }
        const edge_type edge = make_canonical_edge(u, v);
        auto it = std::lower_bound(edges_.begin(), edges_.end(), edge);
        if (it != edges_.end() && *it == edge) {
            throw DuplicateEdgeException("Cannot add edge: edge already exists.");
        }
        edges_.insert(it, edge);
    }

    void remove_vertex(const T& vertex) {
        auto it = std::lower_bound(vertices_.begin(), vertices_.end(), vertex);
        if (it == vertices_.end() || !(*it == vertex)) {
            throw VertexNotFoundException("Cannot remove vertex: vertex not found.");
        }
        const T removed_value = *it;
        remove_incident_edges(removed_value);
        vertices_.erase(it);
    }

    void remove_edge(const T& u, const T& v) {
        if (!has_vertex(u) || !has_vertex(v)) {
            throw VertexNotFoundException("Cannot remove edge: one or both vertices not found.");
        }
        if (u == v) {
            throw EdgeNotFoundException("Cannot remove edge: edge not found.");
        }
        const edge_type edge = make_canonical_edge(u, v);
        auto it = std::lower_bound(edges_.begin(), edges_.end(), edge);
        if (it == edges_.end() || !(*it == edge)) {
            throw EdgeNotFoundException("Cannot remove edge: edge not found.");
        }
        edges_.erase(it);
    }

    vertex_iterator remove_vertex(const_vertex_iterator pos) {
        if (pos.vertices_ != &vertices_ || pos.index_ >= vertices_.size()) {
            throw InvalidIteratorException("Cannot remove vertex: iterator is invalid or from another graph.");
        }
        const size_type index = pos.index_;
        const T removed_value = vertices_[index];
        remove_incident_edges(removed_value);
        vertices_.erase(vertices_.begin() + static_cast<difference_type>(index));
        return vertex_iterator(&vertices_, index);
    }

    vertex_iterator remove_vertex(vertex_iterator pos) {
        return remove_vertex(const_vertex_iterator(pos));
    }

    vertex_iterator erase_vertex(const_vertex_iterator pos) {
        return remove_vertex(pos);
    }

    vertex_iterator erase_vertex(vertex_iterator pos) {
        return remove_vertex(pos);
    }

    edge_iterator remove_edge(const_edge_iterator pos) {
        if (pos.edges_ != &edges_ || pos.index_ >= edges_.size()) {
            throw InvalidIteratorException("Cannot remove edge: iterator is invalid or from another graph.");
        }
        const size_type index = pos.index_;
        edges_.erase(edges_.begin() + static_cast<difference_type>(index));
        return edge_iterator(&edges_, index);
    }

    edge_iterator remove_edge(edge_iterator pos) {
        return remove_edge(const_edge_iterator(pos));
    }

    edge_iterator erase_edge(const_edge_iterator pos) {
        return remove_edge(pos);
    }

    edge_iterator erase_edge(edge_iterator pos) {
        return remove_edge(pos);
    }

    // Vertex iterators
    vertex_iterator vertices_begin() noexcept {
        return vertex_iterator(&vertices_, 0);
    }

    const_vertex_iterator vertices_begin() const noexcept {
        return const_vertex_iterator(&vertices_, 0);
    }

    const_vertex_iterator vertices_cbegin() const noexcept {
        return const_vertex_iterator(&vertices_, 0);
    }

    vertex_iterator vertices_end() noexcept {
        return vertex_iterator(&vertices_, vertices_.size());
    }

    const_vertex_iterator vertices_end() const noexcept {
        return const_vertex_iterator(&vertices_, vertices_.size());
    }

    const_vertex_iterator vertices_cend() const noexcept {
        return const_vertex_iterator(&vertices_, vertices_.size());
    }

    reverse_vertex_iterator vertices_rbegin() noexcept {
        return reverse_vertex_iterator(vertices_end());
    }

    const_reverse_vertex_iterator vertices_rbegin() const noexcept {
        return const_reverse_vertex_iterator(vertices_end());
    }

    const_reverse_vertex_iterator vertices_crbegin() const noexcept {
        return const_reverse_vertex_iterator(vertices_cend());
    }

    reverse_vertex_iterator vertices_rend() noexcept {
        return reverse_vertex_iterator(vertices_begin());
    }

    const_reverse_vertex_iterator vertices_rend() const noexcept {
        return const_reverse_vertex_iterator(vertices_begin());
    }

    const_reverse_vertex_iterator vertices_crend() const noexcept {
        return const_reverse_vertex_iterator(vertices_cbegin());
    }

    // Standard container iterators (delegate to vertex iterators)
    iterator begin() noexcept {
        return vertices_begin();
    }

    const_iterator begin() const noexcept {
        return vertices_begin();
    }

    const_iterator cbegin() const noexcept {
        return vertices_cbegin();
    }

    iterator end() noexcept {
        return vertices_end();
    }

    const_iterator end() const noexcept {
        return vertices_end();
    }

    const_iterator cend() const noexcept {
        return vertices_cend();
    }

    reverse_iterator rbegin() noexcept {
        return vertices_rbegin();
    }

    const_reverse_iterator rbegin() const noexcept {
        return vertices_rbegin();
    }

    const_reverse_iterator crbegin() const noexcept {
        return vertices_crbegin();
    }

    reverse_iterator rend() noexcept {
        return vertices_rend();
    }

    const_reverse_iterator rend() const noexcept {
        return vertices_rend();
    }

    const_reverse_iterator crend() const noexcept {
        return vertices_crend();
    }

    // Edge iterators
    edge_iterator edges_begin() noexcept {
        return edge_iterator(&edges_, 0);
    }

    const_edge_iterator edges_begin() const noexcept {
        return const_edge_iterator(&edges_, 0);
    }

    const_edge_iterator edges_cbegin() const noexcept {
        return const_edge_iterator(&edges_, 0);
    }

    edge_iterator edges_end() noexcept {
        return edge_iterator(&edges_, edges_.size());
    }

    const_edge_iterator edges_end() const noexcept {
        return const_edge_iterator(&edges_, edges_.size());
    }

    const_edge_iterator edges_cend() const noexcept {
        return const_edge_iterator(&edges_, edges_.size());
    }

    reverse_edge_iterator edges_rbegin() noexcept {
        return reverse_edge_iterator(edges_end());
    }

    const_reverse_edge_iterator edges_rbegin() const noexcept {
        return const_reverse_edge_iterator(edges_end());
    }

    const_reverse_edge_iterator edges_crbegin() const noexcept {
        return const_reverse_edge_iterator(edges_cend());
    }

    reverse_edge_iterator edges_rend() noexcept {
        return reverse_edge_iterator(edges_begin());
    }

    const_reverse_edge_iterator edges_rend() const noexcept {
        return const_reverse_edge_iterator(edges_begin());
    }

    const_reverse_edge_iterator edges_crend() const noexcept {
        return const_reverse_edge_iterator(edges_cbegin());
    }

    // Incident edge iterators
    incident_edge_iterator incident_edges_begin(const T& vertex) {
        const T* target = locate_vertex_ptr(vertex);
        return incident_edge_iterator(&edges_, target, find_first_incident_edge_index(target));
    }

    const_incident_edge_iterator incident_edges_begin(const T& vertex) const {
        const T* target = locate_vertex_ptr(vertex);
        return const_incident_edge_iterator(&edges_, target, find_first_incident_edge_index(target));
    }

    const_incident_edge_iterator incident_edges_cbegin(const T& vertex) const {
        const T* target = locate_vertex_ptr(vertex);
        return const_incident_edge_iterator(&edges_, target, find_first_incident_edge_index(target));
    }

    incident_edge_iterator incident_edges_end(const T& vertex) {
        const T* target = locate_vertex_ptr(vertex);
        return incident_edge_iterator(&edges_, target, edges_.size());
    }

    const_incident_edge_iterator incident_edges_end(const T& vertex) const {
        const T* target = locate_vertex_ptr(vertex);
        return const_incident_edge_iterator(&edges_, target, edges_.size());
    }

    const_incident_edge_iterator incident_edges_cend(const T& vertex) const {
        const T* target = locate_vertex_ptr(vertex);
        return const_incident_edge_iterator(&edges_, target, edges_.size());
    }

    reverse_incident_edge_iterator incident_edges_rbegin(const T& vertex) {
        return reverse_incident_edge_iterator(incident_edges_end(vertex));
    }

    const_reverse_incident_edge_iterator incident_edges_rbegin(const T& vertex) const {
        return const_reverse_incident_edge_iterator(incident_edges_end(vertex));
    }

    const_reverse_incident_edge_iterator incident_edges_crbegin(const T& vertex) const {
        return const_reverse_incident_edge_iterator(incident_edges_cend(vertex));
    }

    reverse_incident_edge_iterator incident_edges_rend(const T& vertex) {
        return reverse_incident_edge_iterator(incident_edges_begin(vertex));
    }

    const_reverse_incident_edge_iterator incident_edges_rend(const T& vertex) const {
        return const_reverse_incident_edge_iterator(incident_edges_begin(vertex));
    }

    const_reverse_incident_edge_iterator incident_edges_crend(const T& vertex) const {
        return const_reverse_incident_edge_iterator(incident_edges_cbegin(vertex));
    }

    // Adjacent vertex iterators
    adjacent_vertex_iterator adjacent_vertices_begin(const T& vertex) {
        const T* target = locate_vertex_ptr(vertex);
        return adjacent_vertex_iterator(&edges_, target, find_first_incident_edge_index(target));
    }

    const_adjacent_vertex_iterator adjacent_vertices_begin(const T& vertex) const {
        const T* target = locate_vertex_ptr(vertex);
        return const_adjacent_vertex_iterator(&edges_, target, find_first_incident_edge_index(target));
    }

    const_adjacent_vertex_iterator adjacent_vertices_cbegin(const T& vertex) const {
        const T* target = locate_vertex_ptr(vertex);
        return const_adjacent_vertex_iterator(&edges_, target, find_first_incident_edge_index(target));
    }

    adjacent_vertex_iterator adjacent_vertices_end(const T& vertex) {
        const T* target = locate_vertex_ptr(vertex);
        return adjacent_vertex_iterator(&edges_, target, edges_.size());
    }

    const_adjacent_vertex_iterator adjacent_vertices_end(const T& vertex) const {
        const T* target = locate_vertex_ptr(vertex);
        return const_adjacent_vertex_iterator(&edges_, target, edges_.size());
    }

    const_adjacent_vertex_iterator adjacent_vertices_cend(const T& vertex) const {
        const T* target = locate_vertex_ptr(vertex);
        return const_adjacent_vertex_iterator(&edges_, target, edges_.size());
    }

    reverse_adjacent_vertex_iterator adjacent_vertices_rbegin(const T& vertex) {
        return reverse_adjacent_vertex_iterator(adjacent_vertices_end(vertex));
    }

    const_reverse_adjacent_vertex_iterator adjacent_vertices_rbegin(const T& vertex) const {
        return const_reverse_adjacent_vertex_iterator(adjacent_vertices_end(vertex));
    }

    const_reverse_adjacent_vertex_iterator adjacent_vertices_crbegin(const T& vertex) const {
        return const_reverse_adjacent_vertex_iterator(adjacent_vertices_cend(vertex));
    }

    reverse_adjacent_vertex_iterator adjacent_vertices_rend(const T& vertex) {
        return reverse_adjacent_vertex_iterator(adjacent_vertices_begin(vertex));
    }

    const_reverse_adjacent_vertex_iterator adjacent_vertices_rend(const T& vertex) const {
        return const_reverse_adjacent_vertex_iterator(adjacent_vertices_begin(vertex));
    }

    const_reverse_adjacent_vertex_iterator adjacent_vertices_crend(const T& vertex) const {
        return const_reverse_adjacent_vertex_iterator(adjacent_vertices_cbegin(vertex));
    }

private:
    static edge_type make_canonical_edge(const T& u, const T& v) {
        return (v < u) ? edge_type(v, u) : edge_type(u, v);
    }

    const T* locate_vertex_ptr(const T& vertex) const {
        auto it = std::lower_bound(vertices_.cbegin(), vertices_.cend(), vertex);
        if (it == vertices_.cend() || !(*it == vertex)) {
            throw VertexNotFoundException("Vertex not found in UndirectedGraph.");
        }
        return std::addressof(*it);
    }

    size_type find_first_incident_edge_index(const T* target) const {
        for (size_type i = 0; i < edges_.size(); ++i) {
            if (edges_[i].first == *target || edges_[i].second == *target) {
                return i;
            }
        }
        return edges_.size();
    }

    void remove_incident_edges(const T& vertex) {
        edges_.erase(
            std::remove_if(edges_.begin(), edges_.end(),
                [&vertex](const edge_type& edge) {
                    return edge.first == vertex || edge.second == vertex;
                }),
            edges_.end());
    }

    std::vector<T> vertices_;
    std::vector<edge_type> edges_;
};

template <typename T>
std::ostream& operator<<(std::ostream& os, const UndirectedGraph<T>& graph) {
    os << "UndirectedGraph(vertices=[";
    bool first_vertex = true;
    std::for_each(graph.vertices_cbegin(), graph.vertices_cend(),
        [&os, &first_vertex](const T& vertex) {
            if (!first_vertex) {
                os << ", ";
            }
            os << vertex;
            first_vertex = false;
        });
    os << "], edges=[";
    bool first_edge = true;
    std::for_each(graph.edges_cbegin(), graph.edges_cend(),
        [&os, &first_edge](const typename UndirectedGraph<T>::edge_type& edge) {
            if (!first_edge) {
                os << ", ";
            }
            os << '(' << edge.first << " -- " << edge.second << ')';
            first_edge = false;
        });
    os << "])";
    return os;
}

}  // namespace lab4

#endif  // LAB4_UNDIRECTED_GRAPH_HPP
