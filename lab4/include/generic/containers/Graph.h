#pragma once

#include <algorithm>
#include <cstddef>
#include <iosfwd>
#include <iterator>
#include <limits>
#include <sstream>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

#include "generic/exceptions/EdgeAlreadyExistsException.h"
#include "generic/exceptions/EdgeNotFoundException.h"
#include "generic/exceptions/InvalidGraphOperationException.h"
#include "generic/exceptions/VertexAlreadyExistsException.h"
#include "generic/exceptions/VertexNotFoundException.h"

namespace generic {

template <typename VertexType>
class Graph;

template <typename VertexType>
std::ostream& operator<<(std::ostream& output, const Graph<VertexType>& graph);

template <typename VertexType>
class Graph {
public:
    using vertex_type = VertexType;
    using edge_type = std::pair<VertexType, VertexType>;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;

private:
    static constexpr size_type kNoPosition = std::numeric_limits<size_type>::max();

    std::vector<VertexType> vertices_;
    std::vector<std::vector<bool>> adjacency_;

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
                if (adjacency_[row][column]) {
                    edges.push_back(makeEdge(row, column));
                    if (vertices_[column] < vertices_[row]) {
                        std::swap(edges.back().first, edges.back().second);
                    }
                }
            }
        }
        std::sort(edges.begin(), edges.end());
        return edges;
    }

    [[nodiscard]] bool edgesMatch(const Graph& other) const {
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

    [[nodiscard]] edge_type makeEdge(size_type first, size_type second) const {
        if (second < first) {
            std::swap(first, second);
        }
        return edge_type(vertices_[first], vertices_[second]);
    }

    [[nodiscard]] bool findEdgeForward(size_type startRow, size_type startColumn,
                                       size_type& resultRow, size_type& resultColumn) const {
        const size_type count = vertices_.size();
        if (startRow >= count) {
            return false;
        }
        for (size_type row = startRow; row < count; ++row) {
            size_type column = (row == startRow) ? startColumn : row + 1;
            if (column < row + 1) {
                column = row + 1;
            }
            for (; column < count; ++column) {
                if (adjacency_[row][column]) {
                    resultRow = row;
                    resultColumn = column;
                    return true;
                }
            }
        }
        return false;
    }

    [[nodiscard]] bool findEdgeBackward(size_type limitRow, size_type limitColumn,
                                        size_type& resultRow, size_type& resultColumn) const {
        const size_type count = vertices_.size();
        const size_type firstRow = (limitRow < count) ? limitRow + 1 : count;
        for (size_type row = firstRow; row > 0;) {
            --row;
            size_type limit = (row == limitRow) ? limitColumn : count;
            if (limit > count) {
                limit = count;
            }
            while (limit > row + 1) {
                --limit;
                if (adjacency_[row][limit]) {
                    resultRow = row;
                    resultColumn = limit;
                    return true;
                }
            }
        }
        return false;
    }

    [[nodiscard]] bool findNeighborForward(size_type anchor, size_type start,
                                           size_type& result) const {
        for (size_type index = start; index < vertices_.size(); ++index) {
            if (index != anchor && adjacency_[anchor][index]) {
                result = index;
                return true;
            }
        }
        return false;
    }

    [[nodiscard]] bool findNeighborBackward(size_type anchor, size_type limitExclusive,
                                            size_type& result) const {
        for (size_type index = limitExclusive; index > 0;) {
            --index;
            if (index != anchor && adjacency_[anchor][index]) {
                result = index;
                return true;
            }
        }
        return false;
    }

    [[nodiscard]] size_type firstNeighbor(size_type anchor) const {
        size_type neighbor = kNoPosition;
        if (findNeighborForward(anchor, 0, neighbor)) {
            return neighbor;
        }
        return kNoPosition;
    }

    void swap(Graph& other) noexcept {
        vertices_.swap(other.vertices_);
        adjacency_.swap(other.adjacency_);
    }

    void removeVertexAt(size_type index) {
        vertices_.erase(vertices_.begin() + static_cast<difference_type>(index));
        adjacency_.erase(adjacency_.begin() + static_cast<difference_type>(index));
        for (auto& row : adjacency_) {
            row.erase(row.begin() + static_cast<difference_type>(index));
        }
    }

    template <bool IsConst>
    class BasicVertexIterator {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = VertexType;
        using difference_type = std::ptrdiff_t;
        using pointer = const VertexType*;
        using reference = const VertexType&;

        BasicVertexIterator() = default;

        template <bool OtherConst, typename = std::enable_if_t<IsConst && !OtherConst>>
        BasicVertexIterator(const BasicVertexIterator<OtherConst>& other) noexcept
            : graph_(other.graph_), index_(other.index_) {}

        [[nodiscard]] reference operator*() const {
            ensureDereferenceable();
            return graph_->vertices_[index_];
        }

        [[nodiscard]] pointer operator->() const {
            return &(**this);
        }

        BasicVertexIterator& operator++() {
            ensureIncrementable();
            ++index_;
            return *this;
        }

        BasicVertexIterator operator++(int) {
            BasicVertexIterator copy = *this;
            ++(*this);
            return copy;
        }

        BasicVertexIterator& operator--() {
            ensureDecrementable();
            --index_;
            return *this;
        }

        BasicVertexIterator operator--(int) {
            BasicVertexIterator copy = *this;
            --(*this);
            return copy;
        }

        template <bool OtherConst>
        bool operator==(const BasicVertexIterator<OtherConst>& other) const noexcept {
            return graph_ == other.graph_ && index_ == other.index_;
        }

        template <bool OtherConst>
        bool operator!=(const BasicVertexIterator<OtherConst>& other) const noexcept {
            return !(*this == other);
        }

    private:
        using GraphPointer = std::conditional_t<IsConst, const Graph*, Graph*>;

        friend class Graph;
        template <bool OtherConst>
        friend class BasicVertexIterator;

        BasicVertexIterator(GraphPointer graph, size_type index) noexcept
            : graph_(graph), index_(index) {}

        void ensureDereferenceable() const {
            if (graph_ == nullptr || index_ >= graph_->vertices_.size()) {
                throw InvalidGraphOperationException("Vertex iterator is not dereferenceable");
            }
        }

        void ensureIncrementable() const {
            if (graph_ == nullptr || index_ >= graph_->vertices_.size()) {
                throw InvalidGraphOperationException("Cannot increment vertex iterator");
            }
        }

        void ensureDecrementable() const {
            if (graph_ == nullptr || index_ == 0 || index_ > graph_->vertices_.size()) {
                throw InvalidGraphOperationException("Cannot decrement vertex iterator");
            }
        }

        GraphPointer graph_ = nullptr;
        size_type index_ = 0;
    };

    template <bool IsConst>
    class BasicEdgeIterator {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = edge_type;
        using difference_type = std::ptrdiff_t;
        using pointer = void;
        using reference = edge_type;

        BasicEdgeIterator() = default;

        template <bool OtherConst, typename = std::enable_if_t<IsConst && !OtherConst>>
        BasicEdgeIterator(const BasicEdgeIterator<OtherConst>& other) noexcept
            : graph_(other.graph_), row_(other.row_), column_(other.column_) {}

        [[nodiscard]] reference operator*() const {
            ensureDereferenceable();
            return graph_->makeEdge(row_, column_);
        }

        BasicEdgeIterator& operator++() {
            ensureIncrementable();
            size_type nextRow = kNoPosition;
            size_type nextColumn = kNoPosition;
            if (graph_->findEdgeForward(row_, column_ + 1, nextRow, nextColumn)) {
                row_ = nextRow;
                column_ = nextColumn;
            } else {
                row_ = kNoPosition;
                column_ = kNoPosition;
            }
            return *this;
        }

        BasicEdgeIterator operator++(int) {
            BasicEdgeIterator copy = *this;
            ++(*this);
            return copy;
        }

        BasicEdgeIterator& operator--() {
            ensureGraphAttached();
            const size_type limitRow = isEnd() ? graph_->vertexCount() : row_;
            const size_type limitColumn = isEnd() ? graph_->vertexCount() : column_;
            size_type previousRow = kNoPosition;
            size_type previousColumn = kNoPosition;
            if (!graph_->findEdgeBackward(limitRow, limitColumn, previousRow, previousColumn)) {
                throw InvalidGraphOperationException("Cannot decrement edge iterator");
            }
            row_ = previousRow;
            column_ = previousColumn;
            return *this;
        }

        BasicEdgeIterator operator--(int) {
            BasicEdgeIterator copy = *this;
            --(*this);
            return copy;
        }

        template <bool OtherConst>
        bool operator==(const BasicEdgeIterator<OtherConst>& other) const noexcept {
            return graph_ == other.graph_ && row_ == other.row_ && column_ == other.column_;
        }

        template <bool OtherConst>
        bool operator!=(const BasicEdgeIterator<OtherConst>& other) const noexcept {
            return !(*this == other);
        }

    private:
        using GraphPointer = std::conditional_t<IsConst, const Graph*, Graph*>;

        friend class Graph;
        template <bool OtherConst>
        friend class BasicEdgeIterator;

        BasicEdgeIterator(GraphPointer graph, size_type row, size_type column) noexcept
            : graph_(graph), row_(row), column_(column) {}

        [[nodiscard]] bool isEnd() const noexcept {
            return row_ == kNoPosition && column_ == kNoPosition;
        }

        void ensureGraphAttached() const {
            if (graph_ == nullptr) {
                throw InvalidGraphOperationException("Edge iterator is not attached to a graph");
            }
        }

        void ensureIncrementable() const {
            ensureGraphAttached();
            if (isEnd()) {
                throw InvalidGraphOperationException("Cannot increment end edge iterator");
            }
        }

        void ensureDereferenceable() const {
            ensureIncrementable();
            if (row_ >= graph_->vertexCount() || column_ >= graph_->vertexCount() || row_ >= column_ ||
                !graph_->adjacency_[row_][column_]) {
                throw InvalidGraphOperationException("Edge iterator is not dereferenceable");
            }
        }

        GraphPointer graph_ = nullptr;
        size_type row_ = kNoPosition;
        size_type column_ = kNoPosition;
    };

    template <bool IsConst>
    class BasicIncidentEdgeIterator {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = edge_type;
        using difference_type = std::ptrdiff_t;
        using pointer = void;
        using reference = edge_type;

        BasicIncidentEdgeIterator() = default;

        template <bool OtherConst, typename = std::enable_if_t<IsConst && !OtherConst>>
        BasicIncidentEdgeIterator(const BasicIncidentEdgeIterator<OtherConst>& other) noexcept
            : graph_(other.graph_), anchor_(other.anchor_), neighbor_(other.neighbor_) {}

        [[nodiscard]] reference operator*() const {
            ensureDereferenceable();
            return graph_->makeEdge(anchor_, neighbor_);
        }

        BasicIncidentEdgeIterator& operator++() {
            ensureIncrementable();
            size_type nextNeighbor = kNoPosition;
            if (graph_->findNeighborForward(anchor_, neighbor_ + 1, nextNeighbor)) {
                neighbor_ = nextNeighbor;
            } else {
                neighbor_ = kNoPosition;
            }
            return *this;
        }

        BasicIncidentEdgeIterator operator++(int) {
            BasicIncidentEdgeIterator copy = *this;
            ++(*this);
            return copy;
        }

        BasicIncidentEdgeIterator& operator--() {
            ensureGraphAttached();
            const size_type limit = isEnd() ? graph_->vertexCount() : neighbor_;
            size_type previousNeighbor = kNoPosition;
            if (!graph_->findNeighborBackward(anchor_, limit, previousNeighbor)) {
                throw InvalidGraphOperationException("Cannot decrement incident edge iterator");
            }
            neighbor_ = previousNeighbor;
            return *this;
        }

        BasicIncidentEdgeIterator operator--(int) {
            BasicIncidentEdgeIterator copy = *this;
            --(*this);
            return copy;
        }

        template <bool OtherConst>
        bool operator==(const BasicIncidentEdgeIterator<OtherConst>& other) const noexcept {
            return graph_ == other.graph_ && anchor_ == other.anchor_ && neighbor_ == other.neighbor_;
        }

        template <bool OtherConst>
        bool operator!=(const BasicIncidentEdgeIterator<OtherConst>& other) const noexcept {
            return !(*this == other);
        }

    private:
        using GraphPointer = std::conditional_t<IsConst, const Graph*, Graph*>;

        friend class Graph;
        template <bool OtherConst>
        friend class BasicIncidentEdgeIterator;

        BasicIncidentEdgeIterator(GraphPointer graph, size_type anchor, size_type neighbor) noexcept
            : graph_(graph), anchor_(anchor), neighbor_(neighbor) {}

        [[nodiscard]] bool isEnd() const noexcept {
            return neighbor_ == kNoPosition;
        }

        void ensureGraphAttached() const {
            if (graph_ == nullptr || anchor_ >= graph_->vertexCount()) {
                throw InvalidGraphOperationException("Incident edge iterator is not attached to a vertex");
            }
        }

        void ensureIncrementable() const {
            ensureGraphAttached();
            if (isEnd()) {
                throw InvalidGraphOperationException("Cannot increment end incident edge iterator");
            }
        }

        void ensureDereferenceable() const {
            ensureIncrementable();
            if (neighbor_ >= graph_->vertexCount() || !graph_->adjacency_[anchor_][neighbor_]) {
                throw InvalidGraphOperationException("Incident edge iterator is not dereferenceable");
            }
        }

        GraphPointer graph_ = nullptr;
        size_type anchor_ = kNoPosition;
        size_type neighbor_ = kNoPosition;
    };

    template <bool IsConst>
    class BasicAdjacentVertexIterator {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = VertexType;
        using difference_type = std::ptrdiff_t;
        using pointer = const VertexType*;
        using reference = const VertexType&;

        BasicAdjacentVertexIterator() = default;

        template <bool OtherConst, typename = std::enable_if_t<IsConst && !OtherConst>>
        BasicAdjacentVertexIterator(const BasicAdjacentVertexIterator<OtherConst>& other) noexcept
            : graph_(other.graph_), anchor_(other.anchor_), neighbor_(other.neighbor_) {}

        [[nodiscard]] reference operator*() const {
            ensureDereferenceable();
            return graph_->vertices_[neighbor_];
        }

        [[nodiscard]] pointer operator->() const {
            return &(**this);
        }

        BasicAdjacentVertexIterator& operator++() {
            ensureIncrementable();
            size_type nextNeighbor = kNoPosition;
            if (graph_->findNeighborForward(anchor_, neighbor_ + 1, nextNeighbor)) {
                neighbor_ = nextNeighbor;
            } else {
                neighbor_ = kNoPosition;
            }
            return *this;
        }

        BasicAdjacentVertexIterator operator++(int) {
            BasicAdjacentVertexIterator copy = *this;
            ++(*this);
            return copy;
        }

        BasicAdjacentVertexIterator& operator--() {
            ensureGraphAttached();
            const size_type limit = isEnd() ? graph_->vertexCount() : neighbor_;
            size_type previousNeighbor = kNoPosition;
            if (!graph_->findNeighborBackward(anchor_, limit, previousNeighbor)) {
                throw InvalidGraphOperationException("Cannot decrement adjacent vertex iterator");
            }
            neighbor_ = previousNeighbor;
            return *this;
        }

        BasicAdjacentVertexIterator operator--(int) {
            BasicAdjacentVertexIterator copy = *this;
            --(*this);
            return copy;
        }

        template <bool OtherConst>
        bool operator==(const BasicAdjacentVertexIterator<OtherConst>& other) const noexcept {
            return graph_ == other.graph_ && anchor_ == other.anchor_ && neighbor_ == other.neighbor_;
        }

        template <bool OtherConst>
        bool operator!=(const BasicAdjacentVertexIterator<OtherConst>& other) const noexcept {
            return !(*this == other);
        }

    private:
        using GraphPointer = std::conditional_t<IsConst, const Graph*, Graph*>;

        friend class Graph;
        template <bool OtherConst>
        friend class BasicAdjacentVertexIterator;

        BasicAdjacentVertexIterator(GraphPointer graph, size_type anchor, size_type neighbor) noexcept
            : graph_(graph), anchor_(anchor), neighbor_(neighbor) {}

        [[nodiscard]] bool isEnd() const noexcept {
            return neighbor_ == kNoPosition;
        }

        void ensureGraphAttached() const {
            if (graph_ == nullptr || anchor_ >= graph_->vertexCount()) {
                throw InvalidGraphOperationException("Adjacent vertex iterator is not attached to a vertex");
            }
        }

        void ensureIncrementable() const {
            ensureGraphAttached();
            if (isEnd()) {
                throw InvalidGraphOperationException("Cannot increment end adjacent vertex iterator");
            }
        }

        void ensureDereferenceable() const {
            ensureIncrementable();
            if (neighbor_ >= graph_->vertexCount() || !graph_->adjacency_[anchor_][neighbor_]) {
                throw InvalidGraphOperationException("Adjacent vertex iterator is not dereferenceable");
            }
        }

        GraphPointer graph_ = nullptr;
        size_type anchor_ = kNoPosition;
        size_type neighbor_ = kNoPosition;
    };

public:
    using vertex_iterator = BasicVertexIterator<false>;
    using const_vertex_iterator = BasicVertexIterator<true>;
    using vertex_reverse_iterator = std::reverse_iterator<vertex_iterator>;
    using const_vertex_reverse_iterator = std::reverse_iterator<const_vertex_iterator>;

    using edge_iterator = BasicEdgeIterator<false>;
    using const_edge_iterator = BasicEdgeIterator<true>;
    using edge_reverse_iterator = std::reverse_iterator<edge_iterator>;
    using const_edge_reverse_iterator = std::reverse_iterator<const_edge_iterator>;

    using incident_edge_iterator = BasicIncidentEdgeIterator<false>;
    using const_incident_edge_iterator = BasicIncidentEdgeIterator<true>;
    using incident_edge_reverse_iterator = std::reverse_iterator<incident_edge_iterator>;
    using const_incident_edge_reverse_iterator = std::reverse_iterator<const_incident_edge_iterator>;

    using adjacent_vertex_iterator = BasicAdjacentVertexIterator<false>;
    using const_adjacent_vertex_iterator = BasicAdjacentVertexIterator<true>;
    using adjacent_vertex_reverse_iterator = std::reverse_iterator<adjacent_vertex_iterator>;
    using const_adjacent_vertex_reverse_iterator = std::reverse_iterator<const_adjacent_vertex_iterator>;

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
        removeVertexAt(requireVertexIndex(vertex));
    }

    void removeVertex(vertex_iterator position) {
        const bool belongsToGraph = position.graph_ == this;
        const bool pointsToVertex = position.index_ < vertices_.size();
        if (!belongsToGraph || !pointsToVertex) {
            throw InvalidGraphOperationException("Vertex iterator does not point to a vertex of this graph");
        }
        removeVertexAt(position.index_);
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

    void removeEdge(edge_iterator position) {
        if (!positionPointsToEdge(position)) {
            throw InvalidGraphOperationException("Edge iterator does not point to an edge of this graph");
        }
        adjacency_[position.row_][position.column_] = false;
        adjacency_[position.column_][position.row_] = false;
    }

    void clear() noexcept {
        vertices_.clear();
        adjacency_.clear();
    }

    [[nodiscard]] vertex_iterator findVertex(const VertexType& vertex) {
        const size_type index = findVertexIndex(vertex);
        if (index == vertices_.size()) {
            return verticesEnd();
        }
        return vertex_iterator(this, index);
    }

    [[nodiscard]] const_vertex_iterator findVertex(const VertexType& vertex) const {
        const size_type index = findVertexIndex(vertex);
        if (index == vertices_.size()) {
            return verticesEnd();
        }
        return const_vertex_iterator(this, index);
    }

    [[nodiscard]] edge_iterator findEdge(const VertexType& from, const VertexType& to) {
        const size_type fromIndex = findVertexIndex(from);
        const size_type toIndex = findVertexIndex(to);
        if (fromIndex == vertices_.size() || toIndex == vertices_.size() || fromIndex == toIndex ||
            !adjacency_[fromIndex][toIndex]) {
            return edgesEnd();
        }
        return edge_iterator(this, std::min(fromIndex, toIndex), std::max(fromIndex, toIndex));
    }

    [[nodiscard]] const_edge_iterator findEdge(const VertexType& from, const VertexType& to) const {
        const size_type fromIndex = findVertexIndex(from);
        const size_type toIndex = findVertexIndex(to);
        if (fromIndex == vertices_.size() || toIndex == vertices_.size() || fromIndex == toIndex ||
            !adjacency_[fromIndex][toIndex]) {
            return edgesEnd();
        }
        return const_edge_iterator(this, std::min(fromIndex, toIndex), std::max(fromIndex, toIndex));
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
        return edgesMatch(other);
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

    [[nodiscard]] vertex_iterator verticesBegin() noexcept {
        return vertex_iterator(this, 0);
    }

    [[nodiscard]] const_vertex_iterator verticesBegin() const noexcept {
        return const_vertex_iterator(this, 0);
    }

    [[nodiscard]] vertex_iterator verticesEnd() noexcept {
        return vertex_iterator(this, vertices_.size());
    }

    [[nodiscard]] const_vertex_iterator verticesEnd() const noexcept {
        return const_vertex_iterator(this, vertices_.size());
    }

    [[nodiscard]] vertex_reverse_iterator verticesRBegin() noexcept {
        return vertex_reverse_iterator(verticesEnd());
    }

    [[nodiscard]] const_vertex_reverse_iterator verticesRBegin() const noexcept {
        return const_vertex_reverse_iterator(verticesEnd());
    }

    [[nodiscard]] vertex_reverse_iterator verticesREnd() noexcept {
        return vertex_reverse_iterator(verticesBegin());
    }

    [[nodiscard]] const_vertex_reverse_iterator verticesREnd() const noexcept {
        return const_vertex_reverse_iterator(verticesBegin());
    }

    [[nodiscard]] edge_iterator edgesBegin() {
        size_type row = kNoPosition;
        size_type column = kNoPosition;
        if (findEdgeForward(0, 1, row, column)) {
            return edge_iterator(this, row, column);
        }
        return edge_iterator(this, kNoPosition, kNoPosition);
    }

    [[nodiscard]] const_edge_iterator edgesBegin() const {
        size_type row = kNoPosition;
        size_type column = kNoPosition;
        if (findEdgeForward(0, 1, row, column)) {
            return const_edge_iterator(this, row, column);
        }
        return const_edge_iterator(this, kNoPosition, kNoPosition);
    }

    [[nodiscard]] edge_iterator edgesEnd() noexcept {
        return edge_iterator(this, kNoPosition, kNoPosition);
    }

    [[nodiscard]] const_edge_iterator edgesEnd() const noexcept {
        return const_edge_iterator(this, kNoPosition, kNoPosition);
    }

    [[nodiscard]] edge_reverse_iterator edgesRBegin() {
        return edge_reverse_iterator(edgesEnd());
    }

    [[nodiscard]] const_edge_reverse_iterator edgesRBegin() const {
        return const_edge_reverse_iterator(edgesEnd());
    }

    [[nodiscard]] edge_reverse_iterator edgesREnd() {
        return edge_reverse_iterator(edgesBegin());
    }

    [[nodiscard]] const_edge_reverse_iterator edgesREnd() const {
        return const_edge_reverse_iterator(edgesBegin());
    }

    [[nodiscard]] incident_edge_iterator incidentEdgesBegin(const VertexType& vertex) {
        const size_type anchor = requireVertexIndex(vertex);
        return incident_edge_iterator(this, anchor, firstNeighbor(anchor));
    }

    [[nodiscard]] const_incident_edge_iterator incidentEdgesBegin(const VertexType& vertex) const {
        const size_type anchor = requireVertexIndex(vertex);
        return const_incident_edge_iterator(this, anchor, firstNeighbor(anchor));
    }

    [[nodiscard]] incident_edge_iterator incidentEdgesEnd(const VertexType& vertex) {
        return incident_edge_iterator(this, requireVertexIndex(vertex), kNoPosition);
    }

    [[nodiscard]] const_incident_edge_iterator incidentEdgesEnd(const VertexType& vertex) const {
        return const_incident_edge_iterator(this, requireVertexIndex(vertex), kNoPosition);
    }

    [[nodiscard]] incident_edge_reverse_iterator incidentEdgesRBegin(const VertexType& vertex) {
        return incident_edge_reverse_iterator(incidentEdgesEnd(vertex));
    }

    [[nodiscard]] const_incident_edge_reverse_iterator incidentEdgesRBegin(
        const VertexType& vertex) const {
        return const_incident_edge_reverse_iterator(incidentEdgesEnd(vertex));
    }

    [[nodiscard]] incident_edge_reverse_iterator incidentEdgesREnd(const VertexType& vertex) {
        return incident_edge_reverse_iterator(incidentEdgesBegin(vertex));
    }

    [[nodiscard]] const_incident_edge_reverse_iterator incidentEdgesREnd(
        const VertexType& vertex) const {
        return const_incident_edge_reverse_iterator(incidentEdgesBegin(vertex));
    }

    [[nodiscard]] adjacent_vertex_iterator adjacentVerticesBegin(const VertexType& vertex) {
        const size_type anchor = requireVertexIndex(vertex);
        return adjacent_vertex_iterator(this, anchor, firstNeighbor(anchor));
    }

    [[nodiscard]] const_adjacent_vertex_iterator adjacentVerticesBegin(
        const VertexType& vertex) const {
        const size_type anchor = requireVertexIndex(vertex);
        return const_adjacent_vertex_iterator(this, anchor, firstNeighbor(anchor));
    }

    [[nodiscard]] adjacent_vertex_iterator adjacentVerticesEnd(const VertexType& vertex) {
        return adjacent_vertex_iterator(this, requireVertexIndex(vertex), kNoPosition);
    }

    [[nodiscard]] const_adjacent_vertex_iterator adjacentVerticesEnd(
        const VertexType& vertex) const {
        return const_adjacent_vertex_iterator(this, requireVertexIndex(vertex), kNoPosition);
    }

    [[nodiscard]] adjacent_vertex_reverse_iterator adjacentVerticesRBegin(
        const VertexType& vertex) {
        return adjacent_vertex_reverse_iterator(adjacentVerticesEnd(vertex));
    }

    [[nodiscard]] const_adjacent_vertex_reverse_iterator adjacentVerticesRBegin(
        const VertexType& vertex) const {
        return const_adjacent_vertex_reverse_iterator(adjacentVerticesEnd(vertex));
    }

    [[nodiscard]] adjacent_vertex_reverse_iterator adjacentVerticesREnd(const VertexType& vertex) {
        return adjacent_vertex_reverse_iterator(adjacentVerticesBegin(vertex));
    }

    [[nodiscard]] const_adjacent_vertex_reverse_iterator adjacentVerticesREnd(
        const VertexType& vertex) const {
        return const_adjacent_vertex_reverse_iterator(adjacentVerticesBegin(vertex));
    }

    [[nodiscard]] std::string toString() const {
        std::ostringstream output;
        output << *this;
        return output.str();
    }

private:
    [[nodiscard]] bool positionPointsToEdge(const edge_iterator& position) const {
        const bool belongsToGraph = position.graph_ == this;
        const bool validEndpoints = position.row_ < vertices_.size() &&
                                    position.column_ < vertices_.size() &&
                                    position.row_ < position.column_;
        return belongsToGraph && validEndpoints && adjacency_[position.row_][position.column_];
    }
};

template <typename VertexType>
std::ostream& operator<<(std::ostream& output, const Graph<VertexType>& graph) {
    using GraphType = Graph<VertexType>;
    bool first = true;
    output << "V={";
    std::for_each(graph.verticesBegin(), graph.verticesEnd(),
                  [&output, &first](const VertexType& vertex) {
                      if (!first) {
                          output << ", ";
                      }
                      output << vertex;
                      first = false;
                  });
    output << "}; E={";
    first = true;
    std::for_each(graph.edgesBegin(), graph.edgesEnd(),
                  [&output, &first](const typename GraphType::edge_type& edge) {
                      if (!first) {
                          output << ", ";
                      }
                      output << "(" << edge.first << "," << edge.second << ")";
                      first = false;
                  });
    output << "}";
    return output;
}

} // namespace generic
