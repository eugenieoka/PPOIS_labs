#pragma once

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <tuple>
#include <utility>
#include <vector>

#include "generic/exceptions/EdgeAlreadyExistsException.h"
#include "generic/exceptions/EdgeNotFoundException.h"
#include "generic/exceptions/InvalidGraphOperationException.h"
#include "generic/exceptions/VertexAlreadyExistsException.h"
#include "generic/exceptions/VertexNotFoundException.h"

namespace generic {

template <typename VertexType>
class Graph {
public:
    using vertex_type = VertexType;
    using edge_type = std::pair<VertexType, VertexType>;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;

    Graph() = default;

    Graph(const Graph& other)
        : vertices_(other.vertices_), adjacency_(other.adjacency_) {}

    Graph& operator=(const Graph& other) {
        if (this != &other) {
            Graph copy(other);
            swap(copy);
        }
        return *this;
    }

    ~Graph() = default;

    [[nodiscard]] bool empty() const noexcept {
        return vertices_.empty();
    }

    [[nodiscard]] size_type vertexCount() const noexcept {
        return vertices_.size();
    }

    [[nodiscard]] size_type edgeCount() const noexcept {
        size_type count = 0;
        for (size_type row = 0; row < adjacency_.size(); ++row) {
            for (size_type column = row + 1; column < adjacency_[row].size(); ++column) {
                if (adjacency_[row][column]) {
                    ++count;
                }
            }
        }
        return count;
    }

    [[nodiscard]] bool hasVertex(const VertexType& vertex) const {
        return findVertexIndex(vertex) != vertices_.size();
    }

    [[nodiscard]] bool hasEdge(const VertexType& from, const VertexType& to) const {
        const size_type fromIndex = findVertexIndex(from);
        const size_type toIndex = findVertexIndex(to);
        if (fromIndex == vertices_.size() || toIndex == vertices_.size() || fromIndex == toIndex) {
            return false;
        }
        return adjacency_[fromIndex][toIndex];
    }

    [[nodiscard]] size_type vertexDegree(const VertexType& vertex) const {
        const size_type index = requireVertexIndex(vertex);
        size_type degree = 0;
        for (const bool adjacent : adjacency_[index]) {
            if (adjacent) {
                ++degree;
            }
        }
        return degree;
    }

    [[nodiscard]] size_type edgeDegree(const VertexType& from, const VertexType& to) const {
        const size_type fromIndex = requireVertexIndex(from);
        const size_type toIndex = requireVertexIndex(to);
        if (!adjacency_[fromIndex][toIndex]) {
            throw EdgeNotFoundException("Edge is not present in the graph");
        }
        return 2;
    }

    void addVertex(const VertexType& vertex) {
        if (hasVertex(vertex)) {
            throw VertexAlreadyExistsException("Vertex is already present in the graph");
        }
        vertices_.push_back(vertex);
        for (auto& row : adjacency_) {
            row.push_back(false);
        }
        adjacency_.emplace_back(vertices_.size(), false);
    }

    void addEdge(const VertexType& from, const VertexType& to) {
        const size_type fromIndex = requireVertexIndex(from);
        const size_type toIndex = requireVertexIndex(to);
        if (fromIndex == toIndex) {
            throw InvalidGraphOperationException("Loops are not allowed");
        }
        if (adjacency_[fromIndex][toIndex]) {
            throw EdgeAlreadyExistsException("Edge is already present in the graph");
        }
        adjacency_[fromIndex][toIndex] = true;
        adjacency_[toIndex][fromIndex] = true;
    }

    void removeVertex(const VertexType& vertex) {
        const size_type index = requireVertexIndex(vertex);
        vertices_.erase(vertices_.begin() + static_cast<difference_type>(index));
        adjacency_.erase(adjacency_.begin() + static_cast<difference_type>(index));
        for (auto& row : adjacency_) {
            row.erase(row.begin() + static_cast<difference_type>(index));
        }
    }

    void removeEdge(const VertexType& from, const VertexType& to) {
        const size_type fromIndex = requireVertexIndex(from);
        const size_type toIndex = requireVertexIndex(to);
        if (!adjacency_[fromIndex][toIndex]) {
            throw EdgeNotFoundException("Edge is not present in the graph");
        }
        adjacency_[fromIndex][toIndex] = false;
        adjacency_[toIndex][fromIndex] = false;
    }

    void clear() noexcept {
        vertices_.clear();
        adjacency_.clear();
    }

    bool operator==(const Graph& other) const {
        if (vertices_.size() != other.vertices_.size() || edgeCount() != other.edgeCount()) {
            return false;
        }
        for (const VertexType& vertex : vertices_) {
            if (!other.hasVertex(vertex)) {
                return false;
            }
        }
        for (size_type row = 0; row < vertices_.size(); ++row) {
            for (size_type column = row + 1; column < vertices_.size(); ++column) {
                if (!adjacency_[row][column]) {
                    continue;
                }
                const size_type otherRow = other.findVertexIndex(vertices_[row]);
                const size_type otherColumn = other.findVertexIndex(vertices_[column]);
                if (!other.adjacency_[otherRow][otherColumn]) {
                    return false;
                }
            }
        }
        return true;
    }

    bool operator!=(const Graph& other) const {
        return !(*this == other);
    }

    bool operator<(const Graph& other) const {
        const std::vector<VertexType> ownVertices = sortedVertices();
        const std::vector<VertexType> otherVertices = other.sortedVertices();
        const std::vector<edge_type> ownEdges = sortedEdges();
        const std::vector<edge_type> otherEdges = other.sortedEdges();
        return std::tie(ownVertices, ownEdges) < std::tie(otherVertices, otherEdges);
    }

    bool operator>(const Graph& other) const {
        return other < *this;
    }

    bool operator<=(const Graph& other) const {
        return !(other < *this);
    }

    bool operator>=(const Graph& other) const {
        return !(*this < other);
    }

private:
    [[nodiscard]] size_type findVertexIndex(const VertexType& vertex) const {
        const auto position = std::find(vertices_.begin(), vertices_.end(), vertex);
        return static_cast<size_type>(std::distance(vertices_.begin(), position));
    }

    [[nodiscard]] size_type requireVertexIndex(const VertexType& vertex) const {
        const size_type index = findVertexIndex(vertex);
        if (index == vertices_.size()) {
            throw VertexNotFoundException("Vertex is not present in the graph");
        }
        return index;
    }

    [[nodiscard]] std::vector<VertexType> sortedVertices() const {
        std::vector<VertexType> vertices = vertices_;
        std::sort(vertices.begin(), vertices.end());
        return vertices;
    }

    [[nodiscard]] std::vector<edge_type> sortedEdges() const {
        std::vector<edge_type> edges;
        for (size_type row = 0; row < vertices_.size(); ++row) {
            for (size_type column = row + 1; column < vertices_.size(); ++column) {
                if (!adjacency_[row][column]) {
                    continue;
                }
                if (vertices_[column] < vertices_[row]) {
                    edges.emplace_back(vertices_[column], vertices_[row]);
                } else {
                    edges.emplace_back(vertices_[row], vertices_[column]);
                }
            }
        }
        std::sort(edges.begin(), edges.end());
        return edges;
    }

    void swap(Graph& other) noexcept {
        vertices_.swap(other.vertices_);
        adjacency_.swap(other.adjacency_);
    }

    std::vector<VertexType> vertices_;
    std::vector<std::vector<bool>> adjacency_;
};

} // namespace generic
