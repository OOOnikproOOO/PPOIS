/**
 * @file GraphExceptions.cpp
 * @brief Implementations of domain exception constructors.
 * @author Nikita Momot
 * @date 2026
 */

#include "GraphExceptions.h"

GraphException::GraphException(const std::string& message) : std::runtime_error(message) {}

VertexAlreadyExistsException::VertexAlreadyExistsException(const std::string& message) : GraphException(message) {}

VertexNotFoundException::VertexNotFoundException(const std::string& message) : GraphException(message) {}

EdgeAlreadyExistsException::EdgeAlreadyExistsException(const std::string& message) : GraphException(message) {}

EdgeNotFoundException::EdgeNotFoundException(const std::string& message) : GraphException(message) {}

InvalidEdgeException::InvalidEdgeException(const std::string& message) : GraphException(message) {}

InvalidIteratorException::InvalidIteratorException(const std::string& message) : GraphException(message) {}

EmptyContainerException::EmptyContainerException(const std::string& message) : GraphException(message) {}