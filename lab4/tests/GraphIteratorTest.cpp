#include <gtest/gtest.h>

#include <iterator>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "generic/algorithms/SortableRecord.h"
#include "generic/containers/Graph.h"
#include "generic/exceptions/InvalidGraphOperationException.h"
#include "generic/exceptions/VertexNotFoundException.h"

namespace {

using generic::Graph;
using generic::InvalidGraphOperationException;
using generic::SortableRecord;
using generic::VertexNotFoundException;

using Edge = std::pair<int, int>;

template <typename Iterator>
std::vector<typename std::iterator_traits<Iterator>::value_type> collect(Iterator begin,
                                                                          Iterator end) {
    std::vector<typename std::iterator_traits<Iterator>::value_type> values;
    for (; begin != end; ++begin) {
        values.push_back(*begin);
    }
    return values;
}

Graph<int> makeNumberedGraph() {
    Graph<int> graph;
    graph.addVertex(1);
    graph.addVertex(2);
    graph.addVertex(3);
    graph.addVertex(4);
    graph.addEdge(1, 2);
    graph.addEdge(1, 3);
    graph.addEdge(3, 4);
    return graph;
}

TEST(GraphIteratorTest, VertexIteratorTraversesInBothDirections) {
    Graph<int> graph;
    graph.addVertex(10);
    graph.addVertex(20);
    graph.addVertex(30);

    EXPECT_EQ(collect(graph.verticesBegin(), graph.verticesEnd()), (std::vector<int>{10, 20, 30}));

    auto iterator = graph.verticesBegin();
    EXPECT_EQ(*iterator, 10);
    auto incremented = iterator++;
    EXPECT_EQ(*incremented, 10);
    EXPECT_EQ(*iterator, 20);
    auto decremented = iterator--;
    EXPECT_EQ(*decremented, 20);
    EXPECT_EQ(*iterator, 10);

    auto last = graph.verticesEnd();
    --last;
    EXPECT_EQ(*last, 30);
}

TEST(GraphIteratorTest, VertexReverseAndConstIteratorsWork) {
    const Graph<int> graph = makeNumberedGraph();

    EXPECT_EQ(collect(graph.verticesBegin(), graph.verticesEnd()), (std::vector<int>{1, 2, 3, 4}));
    EXPECT_EQ(collect(graph.verticesRBegin(), graph.verticesREnd()),
              (std::vector<int>{4, 3, 2, 1}));

    Graph<int> mutableGraph = makeNumberedGraph();
    Graph<int>::const_vertex_iterator converted = mutableGraph.verticesBegin();
    EXPECT_EQ(*converted, 1);
}

TEST(GraphIteratorTest, EdgeIteratorTraversesAllEdgesInBothDirections) {
    Graph<int> graph = makeNumberedGraph();

    const std::vector<Edge> expected = {{1, 2}, {1, 3}, {3, 4}};
    EXPECT_EQ(collect(graph.edgesBegin(), graph.edgesEnd()), expected);
    EXPECT_EQ(collect(graph.edgesRBegin(), graph.edgesREnd()),
              (std::vector<Edge>{{3, 4}, {1, 3}, {1, 2}}));

    auto iterator = graph.edgesEnd();
    --iterator;
    EXPECT_EQ(*iterator, (Edge{3, 4}));
    auto previous = iterator--;
    EXPECT_EQ(*previous, (Edge{3, 4}));
    EXPECT_EQ(*iterator, (Edge{1, 3}));
}

TEST(GraphIteratorTest, EmptyGraphHasEmptyEdgeRange) {
    Graph<int> graph;

    EXPECT_EQ(graph.edgesBegin(), graph.edgesEnd());
    EXPECT_EQ(graph.edgesRBegin(), graph.edgesREnd());
    EXPECT_TRUE(graph.empty());
}

TEST(GraphIteratorTest, IncidentEdgeIteratorTraversesEdgesOfVertex) {
    Graph<int> graph = makeNumberedGraph();
    graph.addVertex(5);

    const std::vector<Edge> expected = {{1, 2}, {1, 3}};
    EXPECT_EQ(collect(graph.incidentEdgesBegin(1), graph.incidentEdgesEnd(1)), expected);
    EXPECT_EQ(collect(graph.incidentEdgesRBegin(1), graph.incidentEdgesREnd(1)),
              (std::vector<Edge>{{1, 3}, {1, 2}}));

    auto iterator = graph.incidentEdgesEnd(1);
    --iterator;
    EXPECT_EQ(*iterator, (Edge{1, 3}));
    auto previous = iterator++;
    EXPECT_EQ(*previous, (Edge{1, 3}));
    EXPECT_EQ(iterator, graph.incidentEdgesEnd(1));

    EXPECT_EQ(graph.incidentEdgesBegin(5), graph.incidentEdgesEnd(5));
}

TEST(GraphIteratorTest, AdjacentVertexIteratorTraversesNeighborsOfVertex) {
    Graph<int> graph = makeNumberedGraph();
    graph.addVertex(5);

    EXPECT_EQ(collect(graph.adjacentVerticesBegin(1), graph.adjacentVerticesEnd(1)),
              (std::vector<int>{2, 3}));
    EXPECT_EQ(collect(graph.adjacentVerticesRBegin(1), graph.adjacentVerticesREnd(1)),
              (std::vector<int>{3, 2}));

    auto iterator = graph.adjacentVerticesEnd(1);
    --iterator;
    EXPECT_EQ(*iterator, 3);
    EXPECT_EQ(iterator.operator->(), &(*iterator));
    auto previous = iterator--;
    EXPECT_EQ(*previous, 3);
    EXPECT_EQ(*iterator, 2);
    EXPECT_EQ(graph.adjacentVerticesBegin(5), graph.adjacentVerticesEnd(5));
}

TEST(GraphIteratorTest, ConstIteratorsWorkForEdgesAndAdjacency) {
    const Graph<int> graph = makeNumberedGraph();

    EXPECT_EQ(collect(graph.edgesBegin(), graph.edgesEnd()),
              (std::vector<Edge>{{1, 2}, {1, 3}, {3, 4}}));
    EXPECT_EQ(collect(graph.edgesRBegin(), graph.edgesREnd()),
              (std::vector<Edge>{{3, 4}, {1, 3}, {1, 2}}));
    EXPECT_EQ(collect(graph.incidentEdgesBegin(3), graph.incidentEdgesEnd(3)),
              (std::vector<Edge>{{1, 3}, {3, 4}}));
    EXPECT_EQ(collect(graph.incidentEdgesRBegin(3), graph.incidentEdgesREnd(3)),
              (std::vector<Edge>{{3, 4}, {1, 3}}));
    EXPECT_EQ(collect(graph.adjacentVerticesBegin(3), graph.adjacentVerticesEnd(3)),
              (std::vector<int>{1, 4}));
    EXPECT_EQ(collect(graph.adjacentVerticesRBegin(3), graph.adjacentVerticesREnd(3)),
              (std::vector<int>{4, 1}));

    Graph<int> mutableGraph = makeNumberedGraph();
    Graph<int>::const_edge_iterator edge = mutableGraph.edgesBegin();
    Graph<int>::const_incident_edge_iterator incident = mutableGraph.incidentEdgesBegin(1);
    Graph<int>::const_adjacent_vertex_iterator adjacent = mutableGraph.adjacentVerticesBegin(1);
    EXPECT_EQ(*edge, (Edge{1, 2}));
    EXPECT_EQ(*incident, (Edge{1, 2}));
    EXPECT_EQ(*adjacent, 2);
}

TEST(GraphIteratorTest, FindsVerticesAndEdges) {
    Graph<int> graph = makeNumberedGraph();

    auto vertex = graph.findVertex(3);
    ASSERT_NE(vertex, graph.verticesEnd());
    EXPECT_EQ(*vertex, 3);
    EXPECT_EQ(graph.findVertex(99), graph.verticesEnd());

    auto edge = graph.findEdge(4, 3);
    ASSERT_NE(edge, graph.edgesEnd());
    EXPECT_EQ(*edge, (Edge{3, 4}));
    EXPECT_EQ(graph.findEdge(2, 4), graph.edgesEnd());
    EXPECT_EQ(graph.findEdge(1, 1), graph.edgesEnd());
    EXPECT_EQ(graph.findEdge(1, 99), graph.edgesEnd());

    const Graph<int>& constGraph = graph;
    EXPECT_EQ(*constGraph.findVertex(2), 2);
    EXPECT_EQ(constGraph.findVertex(99), constGraph.verticesEnd());
    EXPECT_EQ(*constGraph.findEdge(1, 2), (Edge{1, 2}));
    EXPECT_EQ(constGraph.findEdge(2, 4), constGraph.edgesEnd());
}

TEST(GraphIteratorTest, RemovesVertexByIterator) {
    Graph<int> graph = makeNumberedGraph();
    auto vertex = graph.findVertex(3);
    ASSERT_NE(vertex, graph.verticesEnd());

    graph.removeVertex(vertex);

    EXPECT_FALSE(graph.hasVertex(3));
    EXPECT_EQ(graph.vertexCount(), 3u);
    EXPECT_EQ(graph.edgeCount(), 1u);
    EXPECT_TRUE(graph.hasEdge(1, 2));
    EXPECT_EQ(collect(graph.verticesBegin(), graph.verticesEnd()),
              (std::vector<int>{1, 2, 4}));
}

TEST(GraphIteratorTest, RemovesEdgeByIterator) {
    Graph<int> graph = makeNumberedGraph();
    auto edge = graph.findEdge(1, 3);
    ASSERT_NE(edge, graph.edgesEnd());

    graph.removeEdge(edge);

    EXPECT_FALSE(graph.hasEdge(1, 3));
    EXPECT_EQ(graph.edgeCount(), 2u);
    EXPECT_EQ(collect(graph.edgesBegin(), graph.edgesEnd()),
              (std::vector<Edge>{{1, 2}, {3, 4}}));
}

TEST(GraphIteratorTest, RejectsInvalidIteratorsOnRemoval) {
    Graph<int> graph = makeNumberedGraph();
    Graph<int> other = makeNumberedGraph();

    EXPECT_THROW(graph.removeVertex(graph.verticesEnd()), InvalidGraphOperationException);
    EXPECT_THROW(graph.removeVertex(other.findVertex(1)), InvalidGraphOperationException);
    EXPECT_THROW(graph.removeVertex(Graph<int>::vertex_iterator()),
                 InvalidGraphOperationException);
    EXPECT_THROW(graph.removeEdge(graph.edgesEnd()), InvalidGraphOperationException);
    EXPECT_THROW(graph.removeEdge(other.findEdge(1, 2)), InvalidGraphOperationException);
    EXPECT_THROW(graph.removeEdge(Graph<int>::edge_iterator()), InvalidGraphOperationException);
}

TEST(GraphIteratorTest, ProducesTextRepresentationWithIterators) {
    Graph<int> graph;
    graph.addVertex(1);
    graph.addVertex(2);
    graph.addEdge(1, 2);

    EXPECT_EQ(graph.toString(), "V={1, 2}; E={(1,2)}");
    std::ostringstream output;
    output << graph;
    EXPECT_EQ(output.str(), "V={1, 2}; E={(1,2)}");

    const Graph<int> emptyGraph;
    EXPECT_EQ(emptyGraph.toString(), "V={}; E={}");

    Graph<SortableRecord> records;
    const SortableRecord first("Alpha", 90);
    const SortableRecord second("Beta", 80);
    records.addVertex(first);
    records.addVertex(second);
    records.addEdge(first, second);
    EXPECT_EQ(records.toString(),
              "V={Alpha (90), Beta (80)}; E={(Alpha (90),Beta (80))}");
}

TEST(GraphIteratorTest, ThrowsOnInvalidIteratorOperations) {
    Graph<int> graph;
    graph.addVertex(1);
    Graph<int> emptyGraph;

    EXPECT_THROW(static_cast<void>(*emptyGraph.verticesBegin()), InvalidGraphOperationException);
    EXPECT_THROW(++emptyGraph.verticesBegin(), InvalidGraphOperationException);
    EXPECT_THROW(--emptyGraph.verticesBegin(), InvalidGraphOperationException);
    EXPECT_THROW(static_cast<void>(*Graph<int>::vertex_iterator()),
                 InvalidGraphOperationException);
    EXPECT_THROW(++Graph<int>::vertex_iterator(), InvalidGraphOperationException);
    EXPECT_THROW(--Graph<int>::vertex_iterator(), InvalidGraphOperationException);

    EXPECT_THROW(static_cast<void>(*graph.edgesBegin()), InvalidGraphOperationException);
    EXPECT_THROW(++graph.edgesBegin(), InvalidGraphOperationException);
    EXPECT_THROW(--graph.edgesBegin(), InvalidGraphOperationException);
    EXPECT_THROW(static_cast<void>(*Graph<int>::edge_iterator()),
                 InvalidGraphOperationException);
    EXPECT_THROW(++Graph<int>::edge_iterator(), InvalidGraphOperationException);
    EXPECT_THROW(--Graph<int>::edge_iterator(), InvalidGraphOperationException);

    auto incident = graph.incidentEdgesBegin(1);
    EXPECT_THROW(static_cast<void>(*incident), InvalidGraphOperationException);
    EXPECT_THROW(++incident, InvalidGraphOperationException);
    EXPECT_THROW(--incident, InvalidGraphOperationException);
    EXPECT_THROW(static_cast<void>(*Graph<int>::incident_edge_iterator()),
                 InvalidGraphOperationException);
    EXPECT_THROW(++Graph<int>::incident_edge_iterator(), InvalidGraphOperationException);
    EXPECT_THROW(--Graph<int>::incident_edge_iterator(), InvalidGraphOperationException);

    auto adjacent = graph.adjacentVerticesBegin(1);
    EXPECT_THROW(static_cast<void>(*adjacent), InvalidGraphOperationException);
    EXPECT_THROW(++adjacent, InvalidGraphOperationException);
    EXPECT_THROW(--adjacent, InvalidGraphOperationException);
    EXPECT_THROW(static_cast<void>(*Graph<int>::adjacent_vertex_iterator()),
                 InvalidGraphOperationException);
    EXPECT_THROW(++Graph<int>::adjacent_vertex_iterator(), InvalidGraphOperationException);
    EXPECT_THROW(--Graph<int>::adjacent_vertex_iterator(), InvalidGraphOperationException);

    EXPECT_THROW(static_cast<void>(graph.incidentEdgesBegin(99)), VertexNotFoundException);
    EXPECT_THROW(static_cast<void>(graph.incidentEdgesEnd(99)), VertexNotFoundException);
    EXPECT_THROW(static_cast<void>(graph.adjacentVerticesBegin(99)), VertexNotFoundException);
    EXPECT_THROW(static_cast<void>(graph.adjacentVerticesEnd(99)), VertexNotFoundException);
}

} // namespace
