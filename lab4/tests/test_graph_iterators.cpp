/**
 * @file test_graph_iterators.cpp
 * @brief Unit tests for bidirectional, reverse, const iterators and erase operations in UndirectedWirthGraph.
 * @author Nikita Momot
 * @date 2026
 */

#include <gtest/gtest.h>
#include <algorithm>
#include <string>
#include <utility>
#include <vector>
#include "GraphExceptions.h"
#include "UndirectedWirthGraph.h"

TEST(WirthGraphIteratorTest, VertexIteratorsForwardReverseConstAndStepOps) {
    UndirectedWirthGraph<int> graph;
    graph.AddVertex(10);
    graph.AddVertex(20);
    graph.AddVertex(30);

    std::vector<int> range_vertices;
    for (int value : graph)
        range_vertices.push_back(value);

    EXPECT_EQ(range_vertices, (std::vector<int>{10, 20, 30}));

    UndirectedWirthGraph<int>::iterator it = graph.begin();
    UndirectedWirthGraph<int>::const_iterator cit = it;
    EXPECT_TRUE(it == cit);
    EXPECT_EQ(*it, 10);
    EXPECT_EQ(*(it++), 10);
    EXPECT_EQ(*it, 20);
    EXPECT_EQ(*(++it), 30);
    EXPECT_EQ(*(it--), 30);
    EXPECT_EQ(*it, 20);
    EXPECT_EQ(*(--it), 10);

    const UndirectedWirthGraph<int>& const_ref = graph;
    std::vector<int> const_vertices(const_ref.begin(), const_ref.end());
    EXPECT_EQ(const_vertices, (std::vector<int>{10, 20, 30}));

    std::vector<int> reverse_vertices(graph.rbegin(), graph.rend());
    EXPECT_EQ(reverse_vertices, (std::vector<int>{30, 20, 10}));

    UndirectedWirthGraph<int>::const_reverse_iterator crit = const_ref.rbegin();
    EXPECT_EQ(*crit, 30);
    std::vector<int> const_reverse(const_ref.crbegin(), const_ref.crend());
    EXPECT_EQ(const_reverse, (std::vector<int>{30, 20, 10}));

    UndirectedWirthGraph<int>::const_reverse_vertex_iterator conv_rit = graph.rbegin();
    EXPECT_EQ(*conv_rit, 30);
}

TEST(WirthGraphIteratorTest, EdgeIteratorsForwardReverseAndArrowAccess) {
    UndirectedWirthGraph<std::string> graph;
    graph.AddVertex("A");
    graph.AddVertex("B");
    graph.AddVertex("C");
    graph.AddEdge("A", "B");
    graph.AddEdge("B", "C");

    auto edge_it = graph.EdgesBegin();
    EXPECT_EQ(edge_it->first, "A");
    EXPECT_EQ(edge_it->second, "B");
    ++edge_it;
    EXPECT_EQ((*edge_it).first, "B");
    EXPECT_EQ((*edge_it).second, "C");
    --edge_it;
    EXPECT_EQ(edge_it->first, "A");

    const auto& const_ref = graph;
    std::vector<std::pair<std::string, std::string>> forward_edges(const_ref.EdgesBegin(), const_ref.EdgesEnd());
    EXPECT_EQ(forward_edges.size(), 2u);
    EXPECT_EQ(forward_edges[0], (std::pair<std::string, std::string>{"A", "B"}));
    EXPECT_EQ(forward_edges[1], (std::pair<std::string, std::string>{"B", "C"}));

    std::vector<std::pair<std::string, std::string>> reverse_edges(const_ref.EdgesRBegin(), const_ref.EdgesREnd());
    EXPECT_EQ(reverse_edges[0], (std::pair<std::string, std::string>{"B", "C"}));
    EXPECT_EQ(reverse_edges[1], (std::pair<std::string, std::string>{"A", "B"}));

    std::vector<std::pair<std::string, std::string>> mut_reverse(graph.EdgesRBegin(), graph.EdgesREnd());
    EXPECT_EQ(mut_reverse, reverse_edges);
}

TEST(WirthGraphIteratorTest, IncidentEdgesAndAdjacentVerticesTraversals) {
    UndirectedWirthGraph<std::string> graph;
    graph.AddVertex("Hub");
    graph.AddVertex("Leaf1");
    graph.AddVertex("Leaf22");
    graph.AddVertex("Solo");
    graph.AddEdge("Hub", "Leaf1");
    graph.AddEdge("Leaf22", "Hub");

    std::vector<std::pair<std::string, std::string>> incident_from_hub(
        graph.IncidentEdgesBegin("Hub"), graph.IncidentEdgesEnd("Hub"));
    ASSERT_EQ(incident_from_hub.size(), 2u);
    EXPECT_EQ(incident_from_hub[0], (std::pair<std::string, std::string>{"Hub", "Leaf1"}));
    EXPECT_EQ(incident_from_hub[1], (std::pair<std::string, std::string>{"Hub", "Leaf22"}));

    auto inc_it = graph.IncidentEdgesBegin("Hub");
    EXPECT_EQ(inc_it->first, "Hub");
    EXPECT_EQ(inc_it->second, "Leaf1");

    const auto& const_ref = graph;
    auto c_inc_it = const_ref.IncidentEdgesCBegin("Hub");
    EXPECT_EQ(c_inc_it->second, "Leaf1");
    std::vector<std::pair<std::string, std::string>> rev_incident(
        const_ref.IncidentEdgesRBegin("Hub"), const_ref.IncidentEdgesREnd("Hub"));
    EXPECT_EQ(rev_incident[0], (std::pair<std::string, std::string>{"Hub", "Leaf22"}));
    EXPECT_EQ(rev_incident[1], (std::pair<std::string, std::string>{"Hub", "Leaf1"}));

    std::vector<std::pair<std::string, std::string>> mut_rev_incident(
        graph.IncidentEdgesRBegin("Hub"), graph.IncidentEdgesREnd("Hub"));
    EXPECT_EQ(mut_rev_incident, rev_incident);

    auto adj_it = graph.AdjacentVerticesBegin("Hub");
    EXPECT_EQ(*adj_it, "Leaf1");
    EXPECT_EQ(adj_it->size(), 5u);
    auto c_adj_it = const_ref.AdjacentVerticesCBegin("Hub");
    EXPECT_EQ(c_adj_it->size(), 5u);
    EXPECT_THROW(--graph.IncidentEdgesBegin("Hub"), InvalidIteratorException);
    EXPECT_THROW(++const_ref.AdjacentVerticesEnd("Hub"), InvalidIteratorException);

    std::vector<std::string> adj_forward(const_ref.AdjacentVerticesBegin("Hub"), const_ref.AdjacentVerticesEnd("Hub"));
    EXPECT_EQ(adj_forward, (std::vector<std::string>{"Leaf1", "Leaf22"}));

    std::vector<std::string> adj_reverse(graph.AdjacentVerticesRBegin("Hub"), graph.AdjacentVerticesREnd("Hub"));
    EXPECT_EQ(adj_reverse, (std::vector<std::string>{"Leaf22", "Leaf1"}));

    std::vector<std::string> const_adj_reverse(
        const_ref.AdjacentVerticesCRBegin("Hub"), const_ref.AdjacentVerticesCREnd("Hub"));
    EXPECT_EQ(const_adj_reverse, adj_reverse);

    EXPECT_TRUE(graph.IncidentEdgesBegin("Solo") == graph.IncidentEdgesEnd("Solo"));
    EXPECT_TRUE(graph.AdjacentVerticesRBegin("Solo") == graph.AdjacentVerticesREnd("Solo"));

    EXPECT_THROW(graph.IncidentEdgesBegin("Missing"), VertexNotFoundException);
    EXPECT_THROW(const_ref.IncidentEdgesCEnd("Missing"), VertexNotFoundException);
    EXPECT_THROW(graph.AdjacentVerticesBegin("Missing"), VertexNotFoundException);
    EXPECT_THROW(const_ref.AdjacentVerticesEnd("Missing"), VertexNotFoundException);
}

TEST(WirthGraphIteratorTest, EraseVertexAndEraseEdgeReturnValidNextIterators) {
    UndirectedWirthGraph<int> graph;
    for (int id = 1; id <= 5; id++)
        graph.AddVertex(id);

    graph.AddEdge(1, 2);
    graph.AddEdge(2, 3);
    graph.AddEdge(3, 4);
    graph.AddEdge(4, 5);

    for (auto edge_it = graph.EdgesBegin(); edge_it != graph.EdgesEnd();) {
        if (edge_it->first == 2 || edge_it->second == 4)
            edge_it = graph.EraseEdge(edge_it);
        else
            ++edge_it;
    }

    EXPECT_EQ(graph.GetEdgeCount(), 2u);
    EXPECT_TRUE(graph.HasEdge(1, 2));
    EXPECT_FALSE(graph.HasEdge(2, 3));
    EXPECT_FALSE(graph.HasEdge(3, 4));
    EXPECT_TRUE(graph.HasEdge(4, 5));

    for (auto vertex_it = graph.cbegin(); vertex_it != graph.cend();) {
        if (*vertex_it % 2 == 0)
            vertex_it = graph.EraseVertex(vertex_it);
        else
            ++vertex_it;
    }

    std::vector<int> remaining_vertices(graph.begin(), graph.end());
    EXPECT_EQ(remaining_vertices, (std::vector<int>{1, 3, 5}));
    EXPECT_EQ(graph.GetEdgeCount(), 0u);
}

TEST(WirthGraphIteratorTest, InvalidIteratorUsageThrowsException) {
    UndirectedWirthGraph<int> empty_graph;
    UndirectedWirthGraph<int>::vertex_iterator default_it;
    EXPECT_THROW(*default_it, InvalidIteratorException);
    EXPECT_THROW(++default_it, InvalidIteratorException);
    EXPECT_THROW(--default_it, InvalidIteratorException);
    EXPECT_THROW(*empty_graph.end(), InvalidIteratorException);
    EXPECT_THROW(++empty_graph.end(), InvalidIteratorException);
    EXPECT_THROW(--empty_graph.begin(), InvalidIteratorException);
    EXPECT_THROW(empty_graph.EraseVertex(default_it), InvalidIteratorException);
    EXPECT_THROW(empty_graph.EraseVertex(empty_graph.cend()), InvalidIteratorException);
    EXPECT_THROW(empty_graph.EraseEdge(empty_graph.EdgesCEnd()), InvalidIteratorException);

    UndirectedWirthGraph<int> first_graph;
    first_graph.AddVertex(1);
    first_graph.AddVertex(2);
    first_graph.AddEdge(1, 2);

    UndirectedWirthGraph<int> second_graph;
    second_graph.AddVertex(1);
    second_graph.AddVertex(2);
    second_graph.AddEdge(1, 2);

    EXPECT_THROW(--first_graph.begin(), InvalidIteratorException);
    EXPECT_THROW(*first_graph.EdgesEnd(), InvalidIteratorException);
    EXPECT_THROW(first_graph.EraseVertex(second_graph.cbegin()), InvalidIteratorException);
    EXPECT_THROW(first_graph.EraseEdge(second_graph.EdgesCBegin()), InvalidIteratorException);
    EXPECT_THROW(--first_graph.AdjacentVerticesBegin(1), InvalidIteratorException);
    EXPECT_THROW(*first_graph.IncidentEdgesEnd(1), InvalidIteratorException);
}