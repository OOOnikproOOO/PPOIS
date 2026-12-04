/**
 * @file UndirectedWirthGraph.h
 * @brief Generic undirected graph container using the modified Wirth structure.
 * @author Nikita Momot
 * @date 2026
 */

#ifndef UNDIRECTED_WIRTH_GRAPH_H
#define UNDIRECTED_WIRTH_GRAPH_H

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <memory>
#include <type_traits>
#include <utility>
#include <vector>
#include "GraphExceptions.h"

/**
 * @brief Generic container representing a simple undirected graph via the modified Wirth structure.
 * @tparam T Type of value stored in each vertex of the graph.
 */
template <typename T>
class UndirectedWirthGraph {
private:
    static constexpr std::size_t kSelfEdgeEndsCount = 2;

    struct NodeLink {
        NodeLink* prev;
        NodeLink* next;
    };

    struct LeaderNode;
    struct EdgeNode;

    struct TrailerNode : NodeLink {
        LeaderNode* owner;
        LeaderNode* target;
        TrailerNode* twin;
        EdgeNode* edge;
        std::pair<T, T> edge_view;

        TrailerNode(LeaderNode* owner_node, LeaderNode* target_node) : NodeLink{this, this}, owner(owner_node), target(target_node), twin(nullptr), edge(nullptr), edge_view(owner_node->key, target_node->key) {}
    };

    struct LeaderNode : NodeLink {
        T key;
        std::size_t degree;
        NodeLink trail_sentinel;

        explicit LeaderNode(const T& value) : NodeLink{this, this}, key(value), degree(0), trail_sentinel{&trail_sentinel, &trail_sentinel} {}
    };
    
    struct EdgeNode : NodeLink {
        TrailerNode* first_half;
        TrailerNode* second_half;
        std::pair<T, T> endpoints;

        EdgeNode(TrailerNode* first, TrailerNode* second) : NodeLink{this, this}, first_half(first), second_half(second), endpoints(first->owner->key, second->owner->key) {}
    };

    struct VertexExtractor {
        static const T& Extract(const NodeLink* link) noexcept {
            return static_cast<const LeaderNode*>(link)->key;
        }
    };

    struct EdgeExtractor {
        static const std::pair<T, T>& Extract(const NodeLink* link) noexcept {
            return static_cast<const EdgeNode*>(link)->endpoints;
        }
    };

    struct IncidentEdgeExtractor {
        static const std::pair<T, T>& Extract(const NodeLink* link) noexcept {
            return static_cast<const TrailerNode*>(link)->edge_view;
        }
    };

    struct AdjacentVertexExtractor {
        static const T& Extract(const NodeLink* link) noexcept {
            return static_cast<const TrailerNode*>(link)->target->key;
        }
    };

    template <typename ValueType, typename Extractor, bool IsConst>
    class WirthIterator {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = ValueType;
        using difference_type = std::ptrdiff_t;
        using pointer = const ValueType*;
        using reference = const ValueType&;

        WirthIterator() noexcept : current_(nullptr), sentinel_(nullptr) {}

        template <bool OtherConst, typename = std::enable_if_t<IsConst && !OtherConst>>
        WirthIterator(const WirthIterator<ValueType, Extractor, OtherConst>& other) noexcept : current_(other.current_), sentinel_(other.sentinel_) {}

        reference operator*() const {
            if (current_ == nullptr || sentinel_ == nullptr || current_ == sentinel_)
                throw InvalidIteratorException("Cannot dereference invalid or end iterator.");

            return Extractor::Extract(current_);
        }

        pointer operator->() const {
            return &(operator*());
        }

        WirthIterator& operator++() {
            if (current_ == nullptr || sentinel_ == nullptr || current_ == sentinel_)
                throw InvalidIteratorException("Cannot increment iterator past end.");

            current_ = current_->next;
            return *this;
        }

        WirthIterator operator++(int) {
            WirthIterator copy(*this);
            ++(*this);
            return copy;
        }

        WirthIterator& operator--() {
            if (current_ == nullptr || sentinel_ == nullptr || current_ == sentinel_->next)
                throw InvalidIteratorException("Cannot decrement iterator before begin.");

            current_ = current_->prev;
            return *this;
        }

        WirthIterator operator--(int) {
            WirthIterator copy(*this);
            --(*this);
            return copy;
        }

        template <bool OtherConst>
        bool operator==(const WirthIterator<ValueType, Extractor, OtherConst>& other) const noexcept {
            return current_ == other.current_ && sentinel_ == other.sentinel_;
        }

        template <bool OtherConst>
        bool operator!=(const WirthIterator<ValueType, Extractor, OtherConst>& other) const noexcept {
            return !(*this == other);
        }

    private:
        friend class UndirectedWirthGraph<T>;
        friend class WirthIterator<ValueType, Extractor, true>;

        NodeLink* current_;
        const NodeLink* sentinel_;

        WirthIterator(NodeLink* current, const NodeLink* sentinel) noexcept : current_(current), sentinel_(sentinel) {}
    };

public:
    using value_type = T;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;
    using reference = T&;
    using const_reference = const T&;
    using pointer = T*;
    using const_pointer = const T*;
    using edge_type = std::pair<T, T>;

    using vertex_iterator = WirthIterator<T, VertexExtractor, false>;
    using const_vertex_iterator = WirthIterator<T, VertexExtractor, true>;
    using reverse_vertex_iterator = std::reverse_iterator<vertex_iterator>;
    using const_reverse_vertex_iterator = std::reverse_iterator<const_vertex_iterator>;

    using iterator = vertex_iterator;
    using const_iterator = const_vertex_iterator;
    using reverse_iterator = reverse_vertex_iterator;
    using const_reverse_iterator = const_reverse_vertex_iterator;

    using edge_iterator = WirthIterator<edge_type, EdgeExtractor, false>;
    using const_edge_iterator = WirthIterator<edge_type, EdgeExtractor, true>;
    using reverse_edge_iterator = std::reverse_iterator<edge_iterator>;
    using const_reverse_edge_iterator = std::reverse_iterator<const_edge_iterator>;

    using incident_edge_iterator = WirthIterator<edge_type, IncidentEdgeExtractor, false>;
    using const_incident_edge_iterator = WirthIterator<edge_type, IncidentEdgeExtractor, true>;
    using reverse_incident_edge_iterator = std::reverse_iterator<incident_edge_iterator>;
    using const_reverse_incident_edge_iterator = std::reverse_iterator<const_incident_edge_iterator>;

    using adjacent_vertex_iterator = WirthIterator<T, AdjacentVertexExtractor, false>;
    using const_adjacent_vertex_iterator = WirthIterator<T, AdjacentVertexExtractor, true>;
    using reverse_adjacent_vertex_iterator = std::reverse_iterator<adjacent_vertex_iterator>;
    using const_reverse_adjacent_vertex_iterator = std::reverse_iterator<const_adjacent_vertex_iterator>;

    /**
     * @brief Default constructor creating an empty graph container.
     */
    UndirectedWirthGraph() noexcept : leader_sentinel_{&leader_sentinel_, &leader_sentinel_}, edge_sentinel_{&edge_sentinel_, &edge_sentinel_}, vertex_count_(0), edge_count_(0) {}

    /**
     * @brief Copy constructor performing a deep copy of vertices and edges.
     * @param other Source graph to copy.
     */
    UndirectedWirthGraph(const UndirectedWirthGraph& other) : UndirectedWirthGraph() {
        try {
            CopyFrom(other);
        } catch (...) {
            Clear();
            throw;
        }
    }

    /**
     * @brief Move constructor transferring ownership of all graph nodes.
     * @param other Source graph to move from.
     */
    UndirectedWirthGraph(UndirectedWirthGraph&& other) noexcept : UndirectedWirthGraph() {
        Swap(other);
    }

    /**
     * @brief Destructor releasing all dynamically allocated nodes.
     */
    ~UndirectedWirthGraph() {
        Clear();
    }

    /**
     * @brief Copy assignment operator using copy-and-swap idiom.
     * @param other Source graph to copy.
     * @return Reference to *this.
     */
    UndirectedWirthGraph& operator=(const UndirectedWirthGraph& other) {
        if (this != &other) {
            UndirectedWirthGraph copy(other);
            Swap(copy);
        }
        return *this;
    }

    /**
     * @brief Move assignment operator.
     * @param other Source graph to move from.
     * @return Reference to *this.
     */
    UndirectedWirthGraph& operator=(UndirectedWirthGraph&& other) noexcept {
        if (this != &other) {
            Clear();
            Swap(other);
        }
        return *this;
    }

    /**
     * @brief Swaps internal state with another graph instance.
     */
    void Swap(UndirectedWirthGraph& other) noexcept {
        SwapRings(leader_sentinel_, other.leader_sentinel_);
        SwapRings(edge_sentinel_, other.edge_sentinel_);
        std::swap(vertex_count_, other.vertex_count_);
        std::swap(edge_count_, other.edge_count_);
    }

    /**
     * @brief Checks whether the graph contains zero vertices.
     */
    bool IsEmpty() const noexcept {
        return vertex_count_ == 0;
    }

    /**
     * @brief Removes all edges and vertices from the graph.
     */
    void Clear() noexcept {
        while (edge_sentinel_.next != &edge_sentinel_)
            UnlinkAndDeleteEdge(static_cast<EdgeNode*>(edge_sentinel_.next));

        while (leader_sentinel_.next != &leader_sentinel_) {
            LeaderNode* leader = static_cast<LeaderNode*>(leader_sentinel_.next);
            UnlinkNode(leader);
            delete leader;
        }
        vertex_count_ = 0;
        edge_count_ = 0;
    }

    /**
     * @brief Returns total number of vertices in the graph.
     */
    size_type GetVertexCount() const noexcept {
        return vertex_count_;
    }

    /**
     * @brief Returns total number of undirected edges in the graph.
     */
    size_type GetEdgeCount() const noexcept {
        return edge_count_;
    }

    /**
     * @brief Checks whether a vertex with the specified value exists.
     */
    bool HasVertex(const T& vertex) const {
        return FindLeader(vertex) != nullptr;
    }

    /**
     * @brief Checks whether an undirected edge connects the two specified vertices.
     */
    bool HasEdge(const T& first, const T& second) const {
        const LeaderNode* first_leader = FindLeader(first);
        if (first_leader == nullptr || FindLeader(second) == nullptr)
            return false;

        return FindTrailer(first_leader, second) != nullptr;
    }

    /**
     * @brief Returns degree (number of incident edges) of the specified vertex.
     */
    size_type GetVertexDegree(const T& vertex) const {
        return RequireLeader(vertex)->degree;
    }

    /**
     * @brief Returns degree of edge (first, second), i.e. number of adjacent edges: deg(u) + deg(v) - 2.
     */
    size_type GetEdgeDegree(const T& first, const T& second) const {
        const LeaderNode* first_leader = RequireLeader(first);
        const LeaderNode* second_leader = RequireLeader(second);
        if (FindTrailer(first_leader, second) == nullptr)
            throw EdgeNotFoundException("Edge between specified vertices does not exist.");

        return first_leader->degree + second_leader->degree - kSelfEdgeEndsCount;
    }

    /**
     * @brief Adds a new isolated vertex to the graph.
     */
    void AddVertex(const T& vertex) {
        if (HasVertex(vertex))
            throw VertexAlreadyExistsException("Vertex already exists in the graph.");

        LeaderNode* new_leader = new LeaderNode(vertex);
        LinkBefore(&leader_sentinel_, new_leader);
        vertex_count_++;
    }

    /**
     * @brief Adds an undirected edge between two existing distinct vertices.
     */
    void AddEdge(const T& first, const T& second) {
        if (first == second)
            throw InvalidEdgeException("Self-loop edges are not permitted in a simple graph.");

        LeaderNode* first_leader = RequireLeader(first);
        LeaderNode* second_leader = RequireLeader(second);
        if (FindTrailer(first_leader, second) != nullptr)
            throw EdgeAlreadyExistsException("Edge already exists between specified vertices.");

        AttachEdgeBetweenLeaders(first_leader, second_leader);
    }

    /**
     * @brief Removes a vertex and all edges incident to it.
     */
    void RemoveVertex(const T& vertex) {
        LeaderNode* leader = RequireLeader(vertex);
        UnlinkAndDeleteLeader(leader);
    }

    /**
     * @brief Removes the undirected edge connecting first and second.
     */
    void RemoveEdge(const T& first, const T& second) {
        LeaderNode* first_leader = RequireLeader(first);
        if (!HasVertex(second))
            throw VertexNotFoundException("Requested vertex does not exist in the graph.");

        TrailerNode* trailer = FindTrailer(first_leader, second);
        if (trailer == nullptr)
            throw EdgeNotFoundException("Edge between specified vertices does not exist.");

        UnlinkAndDeleteEdge(trailer->edge);
    }

    /**
     * @brief Removes the vertex referenced by position and returns an iterator to the next vertex.
     */
    vertex_iterator EraseVertex(const_vertex_iterator position) {
        if (position.sentinel_ != &leader_sentinel_ || position.current_ == nullptr || position.current_ == &leader_sentinel_)
            throw InvalidIteratorException("Cannot erase vertex using invalid or end iterator.");

        NodeLink* next_link = position.current_->next;
        UnlinkAndDeleteLeader(static_cast<LeaderNode*>(position.current_));
        return vertex_iterator(next_link, &leader_sentinel_);
    }

    /**
     * @brief Removes the edge referenced by position and returns an iterator to the next edge.
     */
    edge_iterator EraseEdge(const_edge_iterator position) {
        if (position.sentinel_ != &edge_sentinel_ || position.current_ == nullptr || position.current_ == &edge_sentinel_)
            throw InvalidIteratorException("Cannot erase edge using invalid or end iterator.");

        NodeLink* next_link = position.current_->next;
        UnlinkAndDeleteEdge(static_cast<EdgeNode*>(position.current_));
        return edge_iterator(next_link, &edge_sentinel_);
    }

    vertex_iterator begin() noexcept { return vertex_iterator(leader_sentinel_.next, &leader_sentinel_); }
    vertex_iterator end() noexcept { return vertex_iterator(&leader_sentinel_, &leader_sentinel_); }
    const_vertex_iterator begin() const noexcept { return cbegin(); }
    const_vertex_iterator end() const noexcept { return cend(); }
    const_vertex_iterator cbegin() const noexcept { return const_vertex_iterator(leader_sentinel_.next, &leader_sentinel_); }
    const_vertex_iterator cend() const noexcept { return const_vertex_iterator(const_cast<NodeLink*>(&leader_sentinel_), &leader_sentinel_); }

    reverse_vertex_iterator rbegin() noexcept { return reverse_vertex_iterator(end()); }
    reverse_vertex_iterator rend() noexcept { return reverse_vertex_iterator(begin()); }
    const_reverse_vertex_iterator rbegin() const noexcept { return crbegin(); }
    const_reverse_vertex_iterator rend() const noexcept { return crend(); }
    const_reverse_vertex_iterator crbegin() const noexcept { return const_reverse_vertex_iterator(cend()); }
    const_reverse_vertex_iterator crend() const noexcept { return const_reverse_vertex_iterator(cbegin()); }

    edge_iterator EdgesBegin() noexcept { return edge_iterator(edge_sentinel_.next, &edge_sentinel_); }
    edge_iterator EdgesEnd() noexcept { return edge_iterator(&edge_sentinel_, &edge_sentinel_); }
    const_edge_iterator EdgesBegin() const noexcept { return EdgesCBegin(); }
    const_edge_iterator EdgesEnd() const noexcept { return EdgesCEnd(); }
    const_edge_iterator EdgesCBegin() const noexcept { return const_edge_iterator(edge_sentinel_.next, &edge_sentinel_); }
    const_edge_iterator EdgesCEnd() const noexcept { return const_edge_iterator(const_cast<NodeLink*>(&edge_sentinel_), &edge_sentinel_); }

    reverse_edge_iterator EdgesRBegin() noexcept { return reverse_edge_iterator(EdgesEnd()); }
    reverse_edge_iterator EdgesREnd() noexcept { return reverse_edge_iterator(EdgesBegin()); }
    const_reverse_edge_iterator EdgesRBegin() const noexcept { return EdgesCRBegin(); }
    const_reverse_edge_iterator EdgesREnd() const noexcept { return EdgesCREnd(); }
    const_reverse_edge_iterator EdgesCRBegin() const noexcept { return const_reverse_edge_iterator(EdgesCEnd()); }
    const_reverse_edge_iterator EdgesCREnd() const noexcept { return const_reverse_edge_iterator(EdgesCBegin()); }

    incident_edge_iterator IncidentEdgesBegin(const T& vertex) {
        LeaderNode* leader = RequireLeader(vertex);
        return incident_edge_iterator(leader->trail_sentinel.next, &leader->trail_sentinel);
    }

    incident_edge_iterator IncidentEdgesEnd(const T& vertex) {
        LeaderNode* leader = RequireLeader(vertex);
        return incident_edge_iterator(&leader->trail_sentinel, &leader->trail_sentinel);
    }

    const_incident_edge_iterator IncidentEdgesBegin(const T& vertex) const { return IncidentEdgesCBegin(vertex); }
    const_incident_edge_iterator IncidentEdgesEnd(const T& vertex) const { return IncidentEdgesCEnd(vertex); }

    const_incident_edge_iterator IncidentEdgesCBegin(const T& vertex) const {
        const LeaderNode* leader = RequireLeader(vertex);
        return const_incident_edge_iterator(leader->trail_sentinel.next, &leader->trail_sentinel);
    }

    const_incident_edge_iterator IncidentEdgesCEnd(const T& vertex) const {
        const LeaderNode* leader = RequireLeader(vertex);
        return const_incident_edge_iterator(const_cast<NodeLink*>(&leader->trail_sentinel), &leader->trail_sentinel);
    }

    reverse_incident_edge_iterator IncidentEdgesRBegin(const T& vertex) { return reverse_incident_edge_iterator(IncidentEdgesEnd(vertex)); }
    reverse_incident_edge_iterator IncidentEdgesREnd(const T& vertex) { return reverse_incident_edge_iterator(IncidentEdgesBegin(vertex)); }
    const_reverse_incident_edge_iterator IncidentEdgesRBegin(const T& vertex) const { return IncidentEdgesCRBegin(vertex); }
    const_reverse_incident_edge_iterator IncidentEdgesREnd(const T& vertex) const { return IncidentEdgesCREnd(vertex); }
    const_reverse_incident_edge_iterator IncidentEdgesCRBegin(const T& vertex) const { return const_reverse_incident_edge_iterator(IncidentEdgesCEnd(vertex)); }
    const_reverse_incident_edge_iterator IncidentEdgesCREnd(const T& vertex) const { return const_reverse_incident_edge_iterator(IncidentEdgesCBegin(vertex)); }

    adjacent_vertex_iterator AdjacentVerticesBegin(const T& vertex) {
        LeaderNode* leader = RequireLeader(vertex);
        return adjacent_vertex_iterator(leader->trail_sentinel.next, &leader->trail_sentinel);
    }

    adjacent_vertex_iterator AdjacentVerticesEnd(const T& vertex) {
        LeaderNode* leader = RequireLeader(vertex);
        return adjacent_vertex_iterator(&leader->trail_sentinel, &leader->trail_sentinel);
    }

    const_adjacent_vertex_iterator AdjacentVerticesBegin(const T& vertex) const { return AdjacentVerticesCBegin(vertex); }
    const_adjacent_vertex_iterator AdjacentVerticesEnd(const T& vertex) const { return AdjacentVerticesCEnd(vertex); }

    const_adjacent_vertex_iterator AdjacentVerticesCBegin(const T& vertex) const {
        const LeaderNode* leader = RequireLeader(vertex);
        return const_adjacent_vertex_iterator(leader->trail_sentinel.next, &leader->trail_sentinel);
    }

    const_adjacent_vertex_iterator AdjacentVerticesCEnd(const T& vertex) const {
        const LeaderNode* leader = RequireLeader(vertex);
        return const_adjacent_vertex_iterator(const_cast<NodeLink*>(&leader->trail_sentinel), &leader->trail_sentinel);
    }

    reverse_adjacent_vertex_iterator AdjacentVerticesRBegin(const T& vertex) { return reverse_adjacent_vertex_iterator(AdjacentVerticesEnd(vertex)); }
    reverse_adjacent_vertex_iterator AdjacentVerticesREnd(const T& vertex) { return reverse_adjacent_vertex_iterator(AdjacentVerticesBegin(vertex)); }
    const_reverse_adjacent_vertex_iterator AdjacentVerticesRBegin(const T& vertex) const { return AdjacentVerticesCRBegin(vertex); }
    const_reverse_adjacent_vertex_iterator AdjacentVerticesREnd(const T& vertex) const { return AdjacentVerticesCREnd(vertex); }
    const_reverse_adjacent_vertex_iterator AdjacentVerticesCRBegin(const T& vertex) const { return const_reverse_adjacent_vertex_iterator(AdjacentVerticesCEnd(vertex)); }
    const_reverse_adjacent_vertex_iterator AdjacentVerticesCREnd(const T& vertex) const { return const_reverse_adjacent_vertex_iterator(AdjacentVerticesCBegin(vertex)); }

    bool operator==(const UndirectedWirthGraph& other) const {
        if (vertex_count_ != other.vertex_count_ || edge_count_ != other.edge_count_)
            return false;

        for (const T& vertex : *this) {
            if (!other.HasVertex(vertex))
                return false;
        }
        for (auto it = EdgesCBegin(); it != EdgesCEnd(); ++it) {
            if (!other.HasEdge(it->first, it->second))
                return false;
        }
        return true;
    }

    bool operator!=(const UndirectedWirthGraph& other) const {
        return !(*this == other);
    }

    bool operator<(const UndirectedWirthGraph& other) const {
        std::vector<T> lhs_vertices = CollectSortedVertices();
        std::vector<T> rhs_vertices = other.CollectSortedVertices();
        if (lhs_vertices != rhs_vertices)
            return lhs_vertices < rhs_vertices;

        return CollectSortedEdges() < other.CollectSortedEdges();
    }

    bool operator>(const UndirectedWirthGraph& other) const {
        return other < *this;
    }

    bool operator<=(const UndirectedWirthGraph& other) const {
        return !(other < *this);
    }

    bool operator>=(const UndirectedWirthGraph& other) const {
        return !(*this < other);
    }

    /**
     * @brief Formats graph adjacency list into output stream using container iterators and std::for_each.
     */
    friend std::ostream& operator<<(std::ostream& os, const UndirectedWirthGraph<T>& graph) {
        os << "UndirectedWirthGraph (vertices: " << graph.GetVertexCount() << ", edges: " << graph.GetEdgeCount() << ")";
        std::for_each(graph.cbegin(), graph.cend(), [&os, &graph](const T& vertex) {
            os << "\n  " << vertex << " ->";
            if (graph.GetVertexDegree(vertex) == 0) {
                os << " (none)";
                return;
            }
            std::for_each(graph.AdjacentVerticesCBegin(vertex), graph.AdjacentVerticesCEnd(vertex), [&os](const T& neighbor) { os << " " << neighbor; });
        });
        return os;
    }

private:
    NodeLink leader_sentinel_;
    NodeLink edge_sentinel_;
    size_type vertex_count_;
    size_type edge_count_;

    static void LinkBefore(NodeLink* target, NodeLink* node) noexcept {
        node->next = target;
        node->prev = target->prev;
        target->prev->next = node;
        target->prev = node;
    }

    static void UnlinkNode(NodeLink* node) noexcept {
        node->prev->next = node->next;
        node->next->prev = node->prev;
        node->prev = node;
        node->next = node;
    }

    static void RebindSentinel(NodeLink& dest, NodeLink& src) noexcept {
        if (src.next == &src) {
            dest.prev = &dest;
            dest.next = &dest;
            return;
        }
        dest.next = src.next;
        dest.prev = src.prev;
        dest.next->prev = &dest;
        dest.prev->next = &dest;
        src.prev = &src;
        src.next = &src;
    }

    static void SwapRings(NodeLink& left, NodeLink& right) noexcept {
        NodeLink staging_link{&staging_link, &staging_link};
        RebindSentinel(staging_link, left);
        RebindSentinel(left, right);
        RebindSentinel(right, staging_link);
    }

    LeaderNode* FindLeader(const T& vertex) noexcept {
        for (NodeLink* cur = leader_sentinel_.next; cur != &leader_sentinel_; cur = cur->next) {
            LeaderNode* leader = static_cast<LeaderNode*>(cur);
            if (leader->key == vertex)
                return leader;
        }
        return nullptr;
    }

    const LeaderNode* FindLeader(const T& vertex) const noexcept {
        for (const NodeLink* cur = leader_sentinel_.next; cur != &leader_sentinel_; cur = cur->next) {
            const LeaderNode* leader = static_cast<const LeaderNode*>(cur);
            if (leader->key == vertex)
                return leader;
        }
        return nullptr;
    }

    LeaderNode* RequireLeader(const T& vertex) {
        LeaderNode* leader = FindLeader(vertex);
        if (leader == nullptr)
            throw VertexNotFoundException("Requested vertex does not exist in the graph.");

        return leader;
    }

    const LeaderNode* RequireLeader(const T& vertex) const {
        const LeaderNode* leader = FindLeader(vertex);
        if (leader == nullptr)
            throw VertexNotFoundException("Requested vertex does not exist in the graph.");

        return leader;
    }

    TrailerNode* FindTrailer(const LeaderNode* owner, const T& target_value) noexcept {
        for (NodeLink* cur = owner->trail_sentinel.next; cur != &owner->trail_sentinel; cur = cur->next) {
            TrailerNode* trailer = static_cast<TrailerNode*>(cur);
            if (trailer->target->key == target_value)
                return trailer;
        }
        return nullptr;
    }

    const TrailerNode* FindTrailer(const LeaderNode* owner, const T& target_value) const noexcept {
        for (const NodeLink* cur = owner->trail_sentinel.next; cur != &owner->trail_sentinel; cur = cur->next) {
            const TrailerNode* trailer = static_cast<const TrailerNode*>(cur);
            if (trailer->target->key == target_value)
                return trailer;
        }
        return nullptr;
    }

    void AttachEdgeBetweenLeaders(LeaderNode* first_leader, LeaderNode* second_leader) {
        std::unique_ptr<TrailerNode> first_half(new TrailerNode(first_leader, second_leader));
        std::unique_ptr<TrailerNode> second_half(new TrailerNode(second_leader, first_leader));
        first_half->twin = second_half.get();
        second_half->twin = first_half.get();

        std::unique_ptr<EdgeNode> edge_node(new EdgeNode(first_half.get(), second_half.get()));
        first_half->edge = edge_node.get();
        second_half->edge = edge_node.get();

        LinkBefore(&first_leader->trail_sentinel, first_half.release());
        LinkBefore(&second_leader->trail_sentinel, second_half.release());
        LinkBefore(&edge_sentinel_, edge_node.release());
        first_leader->degree++;
        second_leader->degree++;
        edge_count_++;
    }

    void UnlinkAndDeleteEdge(EdgeNode* edge_node) noexcept {
        TrailerNode* first = edge_node->first_half;
        TrailerNode* second = edge_node->second_half;
        first->owner->degree--;
        second->owner->degree--;
        UnlinkNode(first);
        UnlinkNode(second);
        UnlinkNode(edge_node);
        delete first;
        delete second;
        delete edge_node;
        edge_count_--;
    }

    void UnlinkAndDeleteLeader(LeaderNode* leader) noexcept {
        while (leader->trail_sentinel.next != &leader->trail_sentinel) {
            TrailerNode* trailer = static_cast<TrailerNode*>(leader->trail_sentinel.next);
            UnlinkAndDeleteEdge(trailer->edge);
        }
        UnlinkNode(leader);
        delete leader;
        vertex_count_--;
    }

    void CopyFrom(const UndirectedWirthGraph& other) {
        for (const T& vertex : other)
            AddVertex(vertex);

        for (auto it = other.EdgesCBegin(); it != other.EdgesCEnd(); ++it)
            AddEdge(it->first, it->second);
    }

    std::vector<T> CollectSortedVertices() const {
        std::vector<T> result;
        result.reserve(vertex_count_);
        for (const T& vertex : *this)
            result.push_back(vertex);

        std::sort(result.begin(), result.end());
        return result;
    }

    std::vector<edge_type> CollectSortedEdges() const {
        std::vector<edge_type> result;
        result.reserve(edge_count_);
        for (auto it = EdgesCBegin(); it != EdgesCEnd(); ++it) {
            const T& first_val = (it->first < it->second) ? it->first : it->second;
            const T& second_val = (it->first < it->second) ? it->second : it->first;
            result.emplace_back(first_val, second_val);
        }
        std::sort(result.begin(), result.end());
        return result;
    }
};

#endif
