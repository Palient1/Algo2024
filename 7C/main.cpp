#include <algorithm>
#include <iostream>
#include <span>
#include <vector>

template <typename T = size_t>
class DSU {
 public:
  DSU(const size_t& vert_amount)
      : ancestors_(vert_amount, 0),
        ranks_(vert_amount, 0),
        ancestor_amount_(vert_amount) {
    for (size_t i = 0; i < vert_amount; ++i) {
      ancestors_[i] = i;
    }
  }

  void AddValue(const T& vert1, const T& vert2) { Unite(vert1, vert2); }

  bool AreSame(const T& vert1, const T& vert2) {
    return FindSet(vert1) == FindSet(vert2);
  }

  size_t GetAncestorAmount() const { return ancestor_amount_; }

 private:
  T FindSet(const T& elem) {
    if (elem != ancestors_[elem]) {
      ancestors_[elem] = FindSet(ancestors_[elem]);
    }
    return ancestors_[elem];
  }

  void Unite(const T& vert1, const T& vert2) {
    T ancestor1 = FindSet(vert1);
    T ancestor2 = FindSet(vert2);
    if (ancestor1 != ancestor2) {
      if (ranks_[ancestor1] < ranks_[ancestor2]) {
        std::swap(ancestor1, ancestor2);
      }

      ancestors_[ancestor2] = ancestor1;
      --ancestor_amount_;

      if (ranks_[ancestor2] == ranks_[ancestor1]) {
        ++ranks_[ancestor1];
      }
    }
  }

  std::vector<T> ancestors_;
  std::vector<T> ranks_;
  size_t ancestor_amount_;
};

template <typename Vertex = size_t, typename Weight = size_t>
struct Edge {
  Vertex from;
  Vertex to;
  Weight weight;

  Edge() = default;

  Edge(const Vertex& from, const Vertex& to, const size_t& weight)
      : from(from), to(to), weight(weight) {}

  Weight GetWeight() const { return weight; }

  Vertex GetStart() const { return from; }

  Vertex GetTarget() const { return to; }

  bool operator<(const Edge& edge) { return weight < edge.weight; }
};

template <typename Vertex = size_t,
          template <typename, typename> typename Edge = Edge,
          typename Weight = size_t>
class Graph {
 public:
  using VertexT = Vertex;
  using EdgeT = Edge<Vertex, Weight>;
  using WeightT = Weight;

  Graph(const size_t& vertices, const size_t& edges)
      : edges_(edges), adjacency_(vertices), vert_count_(vertices) {}

  void AddEdge(const VertexT& from, const VertexT& to, const WeightT& weight) {
    adjacency_[from - 1].emplace_back(from - 1, to - 1, weight);
    adjacency_[to - 1].emplace_back(to - 1, from - 1, weight);
    edges_[edge_count_] = {from - 1, to - 1, weight};
    ++edge_count_;
  }

  size_t GetVertexCount() const { return vert_count_; }

  size_t GetEdgeCount() const { return edge_count_; }

  std::vector<EdgeT> GetEdges() const { return edges_; }

  std::span<const EdgeT> GetNeighbors(const size_t& vertex) const {
    return std::span<const EdgeT>(adjacency_[vertex]);
  }

 private:
  std::vector<EdgeT> edges_;
  std::vector<std::vector<EdgeT>> adjacency_;
  size_t edge_count_ = 0;
  size_t vert_count_ = 0;
};

template <typename Graph>
typename Graph::WeightT Kruskal(const Graph& graph) {
  typename Graph::WeightT result = 0;
  DSU dsu(graph.GetVertexCount());

  std::vector<typename Graph::EdgeT> edges = graph.GetEdges();
  std::sort(edges.begin(), edges.end());

  for (const auto& edge : edges) {
    if (dsu.GetAncestorAmount() == 1) {
      break;
    }
    if (dsu.AreSame(edge.GetTarget(), edge.GetStart())) {
      continue;
    }
    result += edge.GetWeight();
    dsu.AddValue(edge.GetStart(), edge.GetTarget());
  }

  return result;
}

void Soulution() {
  size_t vert_amount;
  size_t edge_amount;
  std::cin >> vert_amount >> edge_amount;

  Graph<size_t> graph(vert_amount, edge_amount);

  for (size_t i = 0; i < edge_amount; ++i) {
    size_t from;
    size_t to;
    size_t weight;
    std::cin >> from >> to >> weight;
    graph.AddEdge(from, to, weight);
  }

  std::cout << Kruskal<Graph<size_t>>(graph) << '\n';
}

int main() { Soulution(); }
