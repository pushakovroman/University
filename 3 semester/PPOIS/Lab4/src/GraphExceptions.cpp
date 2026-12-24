#include "GraphExceptions.hpp"

namespace lab4 {

GraphException::GraphException(const std::string& message)
    : std::runtime_error(message) {}

VertexNotFoundException::VertexNotFoundException(const std::string& message)
    : GraphException(message) {}

DuplicateVertexException::DuplicateVertexException(const std::string& message)
    : GraphException(message) {}

EdgeNotFoundException::EdgeNotFoundException(const std::string& message)
    : GraphException(message) {}

DuplicateEdgeException::DuplicateEdgeException(const std::string& message)
    : GraphException(message) {}

SelfLoopException::SelfLoopException(const std::string& message)
    : GraphException(message) {}

InvalidIteratorException::InvalidIteratorException(const std::string& message)
    : GraphException(message) {}

}  // namespace lab4
