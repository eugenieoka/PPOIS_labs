#include <gtest/gtest.h>

#include <string>

#include "generic/algorithms/SortableRecord.h"
#include "generic/containers/Graph.h"
#include "generic/exceptions/EdgeAlreadyExistsException.h"
#include "generic/exceptions/EdgeNotFoundException.h"
#include "generic/exceptions/InvalidGraphOperationException.h"
#include "generic/exceptions/VertexAlreadyExistsException.h"
#include "generic/exceptions/VertexNotFoundException.h"

namespace {

using generic::EdgeAlreadyExistsException;
using generic::EdgeNotFoundException;
using generic::Graph;
using generic::InvalidGraphOperationException;
using generic::SortableRecord;
using generic::VertexAlreadyExistsException;
using generic::VertexNotFoundException;

TEST(GraphTest, NewGraphIsEmpty) {
    const Graph<int> graph;

    EXPECT_TRUE(graph.empty());
    EXPECT_EQ(graph.vertexCount(), 0u);
    EXPECT_EQ(graph.edgeCount(), 0u);
    EXPECT_FALSE(graph.hasVertex(1));
    EXPECT_FALSE(graph.hasEdge(1, 2));
}

TEST(GraphTest, AddsVerticesAndRejectsDuplicates) {
    Graph<int> graph;

    graph.addVertex(10);
    graph.addVertex(20);

    EXPECT_FALSE(graph.empty());
    EXPECT_EQ(graph.vertexCount(), 2u);
    EXPECT_EQ(graph.edgeCount(), 0u);
    EXPECT_TRUE(graph.hasVertex(10));
    EXPECT_TRUE(graph.hasVertex(20));
    EXPECT_FALSE(graph.hasVertex(30));
    EXPECT_EQ(graph.vertexDegree(10), 0u);
    EXPECT_THROW(graph.addVertex(10), VertexAlreadyExistsException);
}

TEST(GraphTest, AddsEdgesAndComputesDegrees) {
    Graph<int> graph;
    graph.addVertex(1);
    graph.addVertex(2);
    graph.addVertex(3);

    graph.addEdge(1, 2);

    EXPECT_TRUE(graph.hasEdge(1, 2));
    EXPECT_TRUE(graph.hasEdge(2, 1));
    EXPECT_EQ(graph.edgeCount(), 1u);
    EXPECT_EQ(graph.vertexDegree(1), 1u);
    EXPECT_EQ(graph.vertexDegree(2), 1u);
    EXPECT_EQ(graph.vertexDegree(3), 0u);
    EXPECT_EQ(graph.edgeDegree(1, 2), 2u);
    EXPECT_THROW(graph.addEdge(2, 1), EdgeAlreadyExistsException);
}

TEST(GraphTest, RejectsLoopsAndEdgesWithMissingVertices) {
    Graph<int> graph;
    graph.addVertex(1);

    EXPECT_THROW(graph.addEdge(1, 1), InvalidGraphOperationException);
    EXPECT_THROW(graph.addEdge(1, 2), VertexNotFoundException);
    EXPECT_THROW(graph.addEdge(2, 1), VertexNotFoundException);
    EXPECT_THROW(static_cast<void>(graph.edgeDegree(1, 2)), VertexNotFoundException);
    EXPECT_THROW(static_cast<void>(graph.vertexDegree(2)), VertexNotFoundException);
}

TEST(GraphTest, RemovesEdgesAndVertices) {
    Graph<int> graph;
    graph.addVertex(1);
    graph.addVertex(2);
    graph.addVertex(3);
    graph.addEdge(1, 2);
    graph.addEdge(2, 3);

    graph.removeEdge(1, 2);
    EXPECT_FALSE(graph.hasEdge(1, 2));
    EXPECT_TRUE(graph.hasEdge(2, 3));
    EXPECT_EQ(graph.edgeCount(), 1u);
    EXPECT_THROW(graph.removeEdge(1, 2), EdgeNotFoundException);
    EXPECT_THROW(graph.removeEdge(1, 4), VertexNotFoundException);

    graph.removeVertex(2);
    EXPECT_EQ(graph.vertexCount(), 2u);
    EXPECT_EQ(graph.edgeCount(), 0u);
    EXPECT_FALSE(graph.hasVertex(2));
    EXPECT_FALSE(graph.hasEdge(1, 3));
    EXPECT_THROW(graph.removeVertex(2), VertexNotFoundException);
    EXPECT_THROW(static_cast<void>(graph.edgeDegree(1, 3)), EdgeNotFoundException);
}

TEST(GraphTest, MatrixRemainsConsistentWhenVerticesAreAddedAfterEdges) {
    Graph<int> graph;
    graph.addVertex(1);
    graph.addVertex(2);
    graph.addEdge(1, 2);
    graph.addVertex(3);
    graph.addEdge(2, 3);

    EXPECT_EQ(graph.edgeCount(), 2u);
    EXPECT_EQ(graph.vertexDegree(2), 2u);
    EXPECT_EQ(graph.edgeDegree(2, 3), 2u);

    graph.removeVertex(1);

    EXPECT_EQ(graph.vertexCount(), 2u);
    EXPECT_EQ(graph.edgeCount(), 1u);
    EXPECT_TRUE(graph.hasEdge(2, 3));
    EXPECT_EQ(graph.vertexDegree(2), 1u);
}

TEST(GraphTest, ClearRemovesAllElements) {
    Graph<int> graph;
    graph.addVertex(1);
    graph.addVertex(2);
    graph.addEdge(1, 2);

    graph.clear();

    EXPECT_TRUE(graph.empty());
    EXPECT_EQ(graph.vertexCount(), 0u);
    EXPECT_EQ(graph.edgeCount(), 0u);
    EXPECT_FALSE(graph.hasVertex(1));
}

TEST(GraphTest, CopyConstructorCreatesIndependentGraph) {
    Graph<int> original;
    original.addVertex(1);
    original.addVertex(2);
    original.addEdge(1, 2);

    Graph<int> copy(original);
    copy.addVertex(3);
    copy.addEdge(2, 3);

    EXPECT_EQ(original.vertexCount(), 2u);
    EXPECT_EQ(original.edgeCount(), 1u);
    EXPECT_FALSE(original.hasVertex(3));
    EXPECT_EQ(copy.vertexCount(), 3u);
    EXPECT_EQ(copy.edgeCount(), 2u);
}

TEST(GraphTest, CopyAssignmentCreatesIndependentGraphAndSupportsSelfAssignment) {
    Graph<int> original;
    original.addVertex(1);
    original.addVertex(2);
    original.addEdge(1, 2);

    Graph<int> assigned;
    assigned = original;
    assigned.removeEdge(1, 2);
    assigned.addVertex(3);

    EXPECT_EQ(original.edgeCount(), 1u);
    EXPECT_EQ(original.vertexCount(), 2u);
    EXPECT_EQ(assigned.edgeCount(), 0u);
    EXPECT_EQ(assigned.vertexCount(), 3u);

    assigned = assigned;
    EXPECT_EQ(assigned.vertexCount(), 3u);
    EXPECT_EQ(assigned.edgeCount(), 0u);
}

TEST(GraphTest, EqualityIgnoresInsertionOrder) {
    Graph<int> first;
    first.addVertex(1);
    first.addVertex(2);
    first.addVertex(3);
    first.addEdge(1, 2);
    first.addEdge(2, 3);

    Graph<int> second;
    second.addVertex(3);
    second.addVertex(1);
    second.addVertex(2);
    second.addEdge(3, 2);
    second.addEdge(1, 2);

    EXPECT_TRUE(first == second);
    EXPECT_FALSE(first != second);
    EXPECT_TRUE(first <= second);
    EXPECT_TRUE(first >= second);
}

TEST(GraphTest, ComparisonOperatorsUseCanonicalGraphOrder) {
    Graph<int> smaller;
    smaller.addVertex(1);

    Graph<int> withoutEdge;
    withoutEdge.addVertex(1);
    withoutEdge.addVertex(2);

    Graph<int> withEdge = withoutEdge;
    withEdge.addEdge(1, 2);

    EXPECT_TRUE(smaller < withoutEdge);
    EXPECT_TRUE(withoutEdge < withEdge);
    EXPECT_TRUE(withEdge > withoutEdge);
    EXPECT_TRUE(smaller <= withoutEdge);
    EXPECT_TRUE(withEdge >= withoutEdge);
    EXPECT_TRUE(withoutEdge != withEdge);
    EXPECT_FALSE(withoutEdge < withoutEdge);
    EXPECT_FALSE(withoutEdge > withoutEdge);
}

TEST(GraphTest, SupportsUserDefinedVertexType) {
    const SortableRecord first("Alpha", 90);
    const SortableRecord second("Beta", 80);
    Graph<SortableRecord> graph;

    graph.addVertex(first);
    graph.addVertex(second);
    graph.addEdge(first, second);

    EXPECT_TRUE(graph.hasVertex(first));
    EXPECT_TRUE(graph.hasEdge(first, second));
    EXPECT_EQ(graph.vertexDegree(first), 1u);
    EXPECT_EQ(graph.edgeDegree(second, first), 2u);
}

} // namespace
