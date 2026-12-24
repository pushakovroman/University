#ifndef LAB4_GRAPH_EXCEPTIONS_HPP
#define LAB4_GRAPH_EXCEPTIONS_HPP

#include <stdexcept>
#include <string>

namespace lab4 {

class GraphException : public std::runtime_error {
public:
    explicit GraphException(const std::string& message);
    ~GraphException() noexcept override = default;
};

class VertexNotFoundException : public GraphException {
public:
    explicit VertexNotFoundException(const std::string& message);
};

class DuplicateVertexException : public GraphException {
public:
    explicit DuplicateVertexException(const std::string& message);
};

class EdgeNotFoundException : public GraphException {
public:
    explicit EdgeNotFoundException(const std::string& message);
};

class DuplicateEdgeException : public GraphException {
public:
    explicit DuplicateEdgeException(const std::string& message);
};

class SelfLoopException : public GraphException {
public:
    explicit SelfLoopException(const std::string& message);
};

class InvalidIteratorException : public GraphException {
public:
    explicit InvalidIteratorException(const std::string& message);
};

}  // namespace lab4

#endif  // LAB4_GRAPH_EXCEPTIONS_HPP
