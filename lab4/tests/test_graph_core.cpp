/**
 * @file test_graph_core.cpp
 * @brief Unit tests for core operations, comparisons and exceptions of UndirectedWirthGraph.
 * @author Nikita Momot
 * @date 2026
 */

#include <gtest/gtest.h>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include "GraphExceptions.h"
#include "ProductItem.h"
#include "UndirectedWirthGraph.h"

TEST(WirthGraphCoreTest, TypeAliasesAndEmptyState) {
    using Graph = UndirectedWirthGraph<int>;
    static_assert(std::is_same<Graph::value_type, int>::value, "value_type mismatch");
    static_assert(std::is_same<Graph::size_type, std::size_t>::value, "size_type mismatch");
    static_assert(std::is_same<Graph::difference_type, std::ptrdiff_t>::value, "difference_type mismatch");
    static_assert(std::is_same<Graph::reference, int&>::value, "reference mismatch");
    static_assert(std::is_same<Graph::const_reference, const int&>::value, "const_reference mismatch");
    static_assert(std::is_same<Graph::pointer, int*>::value, "pointer mismatch");
    static_assert(std::is_same<Graph::const_pointer, const int*>::value, "const_pointer mismatch");
    static_assert(std::is_same<Graph::edge_type, std::pair<int, int>>::value, "edge_type mismatch");

    Graph graph;
    EXPECT_TRUE(graph.IsEmpty());
    EXPECT_EQ(graph.GetVertexCount(), 0u);
    EXPECT_EQ(graph.GetEdgeCount(), 0u);
    EXPECT_FALSE(graph.HasVertex(10));
    EXPECT_FALSE(graph.HasEdge(10, 20));
    graph.Clear();
    EXPECT_TRUE(graph.IsEmpty());
}

TEST(WirthGraphCoreTest, AddRemoveVerticesAndEdgesWithDegrees) {
    UndirectedWirthGraph<int> graph;
    graph.AddVertex(1);
    graph.AddVertex(2);
    graph.AddVertex(3);
    graph.AddVertex(4);

    EXPECT_FALSE(graph.IsEmpty());
    EXPECT_EQ(graph.GetVertexCount(), 4u);
    EXPECT_TRUE(graph.HasVertex(1));
    EXPECT_TRUE(graph.HasVertex(4));
    EXPECT_FALSE(graph.HasVertex(99));

    graph.AddEdge(1, 2);
    graph.AddEdge(2, 3);
    graph.AddEdge(3, 4);
    graph.AddEdge(1, 3);

    EXPECT_EQ(graph.GetEdgeCount(), 4u);
    EXPECT_TRUE(graph.HasEdge(1, 2));
    EXPECT_TRUE(graph.HasEdge(2, 1));
    EXPECT_FALSE(graph.HasEdge(1, 4));
    EXPECT_FALSE(graph.HasEdge(1, 99));
    EXPECT_FALSE(graph.HasEdge(1, 1));

    EXPECT_EQ(graph.GetVertexDegree(1), 2u);
    EXPECT_EQ(graph.GetVertexDegree(3), 3u);
    EXPECT_EQ(graph.GetEdgeDegree(1, 3), 3u);
    EXPECT_EQ(graph.GetEdgeDegree(3, 1), 3u);

    graph.RemoveEdge(2, 1);
    EXPECT_EQ(graph.GetEdgeCount(), 3u);
    EXPECT_FALSE(graph.HasEdge(1, 2));
    EXPECT_EQ(graph.GetVertexDegree(1), 1u);
    EXPECT_EQ(graph.GetVertexDegree(2), 1u);

    graph.RemoveVertex(3);
    EXPECT_EQ(graph.GetVertexCount(), 3u);
    EXPECT_EQ(graph.GetEdgeCount(), 0u);
    EXPECT_FALSE(graph.HasVertex(3));
    EXPECT_EQ(graph.GetVertexDegree(1), 0u);
    EXPECT_EQ(graph.GetVertexDegree(2), 0u);
    EXPECT_EQ(graph.GetVertexDegree(4), 0u);

    graph.Clear();
    EXPECT_TRUE(graph.IsEmpty());
    graph.AddVertex(7);
    EXPECT_EQ(graph.GetVertexCount(), 1u);
}

TEST(WirthGraphCoreTest, ExceptionHierarchyOnInvalidOperations) {
    UndirectedWirthGraph<int> graph;
    graph.AddVertex(10);
    graph.AddVertex(20);
    graph.AddEdge(10, 20);

    EXPECT_THROW(graph.AddVertex(10), VertexAlreadyExistsException);
    EXPECT_THROW(graph.AddEdge(10, 10), InvalidEdgeException);
    EXPECT_THROW(graph.AddEdge(10, 99), VertexNotFoundException);
    EXPECT_THROW(graph.AddEdge(99, 10), VertexNotFoundException);
    EXPECT_THROW(graph.AddEdge(20, 10), EdgeAlreadyExistsException);

    EXPECT_THROW(graph.GetVertexDegree(99), VertexNotFoundException);
    EXPECT_THROW(graph.GetEdgeDegree(10, 99), VertexNotFoundException);
    graph.AddVertex(30);
    EXPECT_THROW(graph.GetEdgeDegree(10, 30), EdgeNotFoundException);

    EXPECT_THROW(graph.RemoveVertex(99), VertexNotFoundException);
    EXPECT_THROW(graph.RemoveEdge(10, 99), VertexNotFoundException);
    EXPECT_THROW(graph.RemoveEdge(99, 10), VertexNotFoundException);
    EXPECT_THROW(graph.RemoveEdge(10, 30), EdgeNotFoundException);
    EXPECT_THROW(graph.RemoveEdge(10, 10), EdgeNotFoundException);

    try {
        throw EmptyContainerException("Container is empty.");
    } catch (const GraphException& err) {
        EXPECT_STREQ(err.what(), "Container is empty.");
    }
}

TEST(WirthGraphCoreTest, CopyMoveAssignmentAndSwapPreserveDeepIndependence) {
    UndirectedWirthGraph<int> original;
    original.AddVertex(1);
    original.AddVertex(2);
    original.AddVertex(3);
    original.AddEdge(1, 2);
    original.AddEdge(2, 3);

    UndirectedWirthGraph<int> copied(original);
    EXPECT_EQ(copied, original);
    copied.AddVertex(4);
    copied.AddEdge(3, 4);
    EXPECT_NE(copied, original);
    EXPECT_FALSE(original.HasVertex(4));

    UndirectedWirthGraph<int> assigned;
    assigned = original;
    EXPECT_EQ(assigned, original);

    UndirectedWirthGraph<int>& self_ref = assigned;
    assigned = self_ref;
    EXPECT_EQ(assigned, original);

    UndirectedWirthGraph<int> moved(std::move(copied));
    EXPECT_TRUE(copied.IsEmpty());
    EXPECT_EQ(moved.GetVertexCount(), 4u);
    EXPECT_TRUE(moved.HasEdge(3, 4));

    UndirectedWirthGraph<int> move_target;
    move_target.AddVertex(100);
    move_target = std::move(moved);
    EXPECT_TRUE(moved.IsEmpty());
    EXPECT_EQ(move_target.GetVertexCount(), 4u);
    EXPECT_FALSE(move_target.HasVertex(100));

    UndirectedWirthGraph<int>& self_move_ref = move_target;
    move_target = std::move(self_move_ref);
    EXPECT_EQ(move_target.GetVertexCount(), 4u);

    UndirectedWirthGraph<int> empty_graph;
    move_target.Swap(empty_graph);
    EXPECT_TRUE(move_target.IsEmpty());
    EXPECT_EQ(empty_graph.GetVertexCount(), 4u);
}

TEST(WirthGraphCoreTest, ComparisonOperatorsAreOrderIndependent) {
    UndirectedWirthGraph<int> first;
    first.AddVertex(1);
    first.AddVertex(2);
    first.AddVertex(3);
    first.AddEdge(1, 2);
    first.AddEdge(2, 3);

    UndirectedWirthGraph<int> second;
    second.AddVertex(3);
    second.AddVertex(1);
    second.AddVertex(2);
    second.AddEdge(3, 2);
    second.AddEdge(2, 1);

    EXPECT_TRUE(first == second);
    EXPECT_FALSE(first != second);
    EXPECT_FALSE(first < second);
    EXPECT_FALSE(first > second);
    EXPECT_TRUE(first <= second);
    EXPECT_TRUE(first >= second);

    UndirectedWirthGraph<int> different_edges(second);
    different_edges.RemoveEdge(2, 3);
    different_edges.AddEdge(1, 3);

    EXPECT_TRUE(different_edges != first);
    EXPECT_TRUE(different_edges < first);
    EXPECT_TRUE(first > different_edges);
    EXPECT_TRUE(different_edges <= first);
    EXPECT_TRUE(first >= different_edges);

    UndirectedWirthGraph<int> smaller_vertex_graph;
    smaller_vertex_graph.AddVertex(0);
    EXPECT_FALSE(smaller_vertex_graph == first);
    EXPECT_TRUE(smaller_vertex_graph < first);
    EXPECT_TRUE(first > smaller_vertex_graph);

    UndirectedWirthGraph<int> same_size_diff_vertices;
    same_size_diff_vertices.AddVertex(10);
    same_size_diff_vertices.AddVertex(20);
    same_size_diff_vertices.AddVertex(30);
    same_size_diff_vertices.AddEdge(10, 20);
    same_size_diff_vertices.AddEdge(20, 30);
    EXPECT_FALSE(same_size_diff_vertices == first);
    EXPECT_TRUE(first < same_size_diff_vertices);
}

TEST(WirthGraphCoreTest, StreamFormattingStringsAndCustomProductItems) {
    UndirectedWirthGraph<std::string> routes;
    std::ostringstream empty_stream;
    empty_stream << routes;
    EXPECT_EQ(empty_stream.str(), "UndirectedWirthGraph (vertices: 0, edges: 0)");

    routes.AddVertex("Minsk");
    routes.AddVertex("Brest");
    routes.AddVertex("Grodno");
    routes.AddVertex("Vitebsk");
    routes.AddEdge("Minsk", "Brest");
    routes.AddEdge("Minsk", "Grodno");
    EXPECT_THROW(routes.AddVertex("Minsk"), VertexAlreadyExistsException);
    EXPECT_THROW(routes.AddEdge("Minsk", "Minsk"), InvalidEdgeException);
    EXPECT_THROW(routes.AddEdge("Brest", "Minsk"), EdgeAlreadyExistsException);
    EXPECT_THROW(routes.AddEdge("Minsk", "Unknown"), VertexNotFoundException);

    std::ostringstream text_stream;
    text_stream << routes;
    const std::string output = text_stream.str();
    EXPECT_NE(output.find("UndirectedWirthGraph (vertices: 4, edges: 2)"), std::string::npos);
    EXPECT_NE(output.find("Minsk -> Brest Grodno"), std::string::npos);
    EXPECT_NE(output.find("Brest -> Minsk"), std::string::npos);
    EXPECT_NE(output.find("Vitebsk -> (none)"), std::string::npos);

    UndirectedWirthGraph<ProductItem> product_graph;
    ProductItem mouse(1, "Mouse", 19.99, 5);
    ProductItem keyboard(2, "Keyboard", 49.99, 4);
    ProductItem headset(3, "Headset", 79.99, 5);
    ProductItem solo(5, "Webcam", 64.99, 4);
    ProductItem missing(4, "Monitor", 199.99, 5);
    product_graph.AddVertex(mouse);
    product_graph.AddVertex(keyboard);
    product_graph.AddVertex(headset);
    product_graph.AddVertex(solo);
    product_graph.AddEdge(mouse, keyboard);
    product_graph.AddEdge(keyboard, headset);

    EXPECT_EQ(product_graph.GetVertexDegree(keyboard), 2u);
    EXPECT_EQ(product_graph.GetEdgeDegree(mouse, keyboard), 1u);
    EXPECT_THROW(product_graph.AddVertex(mouse), VertexAlreadyExistsException);
    EXPECT_THROW(product_graph.AddEdge(mouse, mouse), InvalidEdgeException);
    EXPECT_THROW(product_graph.AddEdge(keyboard, mouse), EdgeAlreadyExistsException);
    EXPECT_THROW(product_graph.AddEdge(mouse, missing), VertexNotFoundException);
    EXPECT_THROW(product_graph.GetVertexDegree(missing), VertexNotFoundException);
    EXPECT_THROW(product_graph.GetEdgeDegree(mouse, headset), EdgeNotFoundException);

    std::ostringstream product_stream;
    product_stream << product_graph;
    EXPECT_NE(product_stream.str().find("[#2] Keyboard ($49.99, rating 4/5) -> [#1] Mouse ($19.99, rating 5/5) [#3] Headset ($79.99, rating 5/5)"), std::string::npos);
    EXPECT_NE(product_stream.str().find("[#5] Webcam ($64.99, rating 4/5) -> (none)"), std::string::npos);
}
