/**
 * @file GraphExceptions.h
 * @brief Domain exception hierarchy for the undirected Wirth graph.
 * @author Nikita Momot
 * @date 2026
 */

#ifndef GRAPH_EXCEPTIONS_H
#define GRAPH_EXCEPTIONS_H

#include <stdexcept>
#include <string>

/**
 * @brief Base exception class for all graph domain errors.
 */
class GraphException : public std::runtime_error {
public:
    /**
     * @brief Constructs a GraphException with an explanatory message.
     * @param message Description of the error.
     */
    explicit GraphException(const std::string& message);
};

/**
 * @brief Thrown when attempting to insert a vertex that already exists in the graph.
 */
class VertexAlreadyExistsException : public GraphException {
public:
    explicit VertexAlreadyExistsException(const std::string& message);
};

/**
 * @brief Thrown when a requested vertex cannot be found in the graph.
 */
class VertexNotFoundException : public GraphException {
public:
    explicit VertexNotFoundException(const std::string& message);
};

/**
 * @brief Thrown when attempting to insert a duplicate edge.
 */
class EdgeAlreadyExistsException : public GraphException {
public:
    explicit EdgeAlreadyExistsException(const std::string& message);
};

/**
 * @brief Thrown when a requested edge does not exist between specified vertices.
 */
class EdgeNotFoundException : public GraphException {
public:
    explicit EdgeNotFoundException(const std::string& message);
};

/**
 * @brief Thrown when an edge violates simple undirected graph invariants.
 */
class InvalidEdgeException : public GraphException {
public:
    explicit InvalidEdgeException(const std::string& message);
};

/**
 * @brief Thrown when dereferencing, advancing out of bounds or erasing with an invalid iterator.
 */
class InvalidIteratorException : public GraphException {
public:
    explicit InvalidIteratorException(const std::string& message);
};

/**
 * @brief Thrown when performing an operation disallowed on an empty container.
 */
class EmptyContainerException : public GraphException {
public:
    explicit EmptyContainerException(const std::string& message);
};

#endif