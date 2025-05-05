#include <cmath>
#include <iostream>
#include <map>
#include <queue>
#include <span>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

// https://pastebin.com/dNR8HTjv

enum Colors { White, Gray, Black };

template <class Vertex = size_t>
struct Edge {
  Edge(const Vertex& from, const Vertex& to) : vertices_(from, to) {}

  const Vertex& GetStart() const { return vertices_.first; }
  const Vertex& GetTarget() const { return vertices_.second; }

 private:
  std::pair<Vertex, Vertex> vertices_;
};

template <typename Vertex = size_t,
          template <typename> typename Edge = Edge>
class Graph {
 public:
  using VertexT = Vertex;
  using EdgeT = Edge<VertexT>;

  Graph(const size_t& vertices) : adjacency_(vertices), vert_count_(vertices) {}

  void AddEdge(const VertexT& from, const VertexT& to) {
    adjacency_[from].emplace_back(from, to);
    adjacency_[to].emplace_back(to, from);
    ++edge_count_;
  }

  size_t GetVertexCount() const { return vert_count_; }

  size_t GetEdgeCount() const { return edge_count_; }

  std::span<const EdgeT> GetNeighbors(const size_t& vertex) const {
    return std::span<const EdgeT>(adjacency_[vertex]);
  }

 private:
  std::vector<std::vector<EdgeT>> adjacency_;
  size_t edge_count_ = 0;
  size_t vert_count_ = 0;
};

template <class Graph, class Visitor>
void DFS(Graph& graph, const typename Graph::VertexT& vertex,
         Visitor& visitor) {
  visitor.DiscoverVertex(vertex);
  for (const auto& edge : graph.GetNeighbors(vertex)) {
    const auto& neighbour = edge.GetTarget();
    if (visitor.GetColor(neighbour) == White) {
      visitor.ExamineEdge(edge);
      DFS(graph, neighbour, visitor);
    }
  }
  visitor.FinishVertex(vertex);
}

template <class Graph>
class AbstractDFSVisitor {
 public:
  virtual void DiscoverVertex(const Graph::VertexT& vertex) = 0;
  virtual void FinishVertex(const Graph::VertexT& vertex) = 0;
  virtual void ExamineEdge(const Graph::EdgeT& edge) = 0;
  virtual Colors GetColor(const Graph::VertexT& vertex) = 0;
  virtual ~AbstractDFSVisitor() = default;

 protected:
  std::unordered_map<typename Graph::VertexT, Colors> colors_;
};

template <class Graph>
class DepthDFSVisitor : public AbstractDFSVisitor<Graph> {
 public:
  void DiscoverVertex(const Graph::VertexT& vertex) final {
    BaseClass::colors_[vertex] = Black;
    depths_[vertex] = current_depth_;
    max_depth_ = std::max(max_depth_, current_depth_);
    ++current_depth_;
  }

  void FinishVertex(const Graph::VertexT& vertex) final {
    if (GetDepth(vertex) == static_cast<size_t>(-1)) {
      return;
    }
    --current_depth_;
  }

  void ExamineEdge(const Graph::EdgeT& edge) final {
    parents_[edge.GetTarget()] = edge.GetStart();
  }

  Colors GetColor(const Graph::VertexT& vertex) final {
    if (BaseClass::colors_.contains(vertex)) {
      return BaseClass::colors_[vertex];
    }
    return White;
  }

  size_t GetDepth(const Graph::VertexT& vertex) {
    if (depths_.contains(vertex)) {
      return depths_[vertex];
    }
    return 0;
  }

  size_t GetMaxDepth() const { return max_depth_; }

  size_t GetParent(const Graph::VertexT& vertex) {
    if (parents_.contains(vertex)) {
      return parents_[vertex];
    }
    return vertex;
  }

  virtual ~DepthDFSVisitor() = default;

 private:
  using BaseClass = AbstractDFSVisitor<Graph>;

  std::unordered_map<typename Graph::VertexT, size_t> depths_;
  std::unordered_map<typename Graph::VertexT, size_t> parents_;
  size_t current_depth_ = 0;
  size_t max_depth_ = 0;
};

template <class Graph>
class LCA {
 public:
  LCA(const Graph& graph, const std::vector<typename Graph::VertexT>& parents,
      const size_t& max_depth)
      : dp_(parents.size(), std::vector<size_t>(std::__lg(max_depth) + 1)) {
    for (size_t i = 0; i < std::__lg(max_depth) + 1; ++i) {
      for (size_t vert = 0; vert < graph.GetVertexCount(); ++vert) {
        if (i == 0) {
          dp_[vert][i] = parents[vert];
          continue;
        }
        dp_[vert][i] = dp_[dp_[vert][i - 1]][i - 1];
      }
    }
  }

  size_t GetDist(const Graph::VertexT& from, const Graph::VertexT& to,
                 const std::vector<typename Graph::VertexT>& depth,
                 const size_t& max_depth) {
    typename Graph::VertexT vertex1 = from;
    typename Graph::VertexT vertex2 = to;
    if (depth[vertex1] > depth[vertex2]) {
      std::swap(vertex1, vertex2);
    }

    size_t delta = depth[vertex2] - depth[vertex1];
    size_t result = delta;

    if (delta != 0) {
      for (size_t i = 0; i < static_cast<size_t>(std::__lg(delta)) + 1; ++i) {
        if ((delta & 1 << i) != 0U) {
          vertex2 = dp_[vertex2][i];
        }
      }
    }

    if (vertex2 == vertex1) {
      return result;
    }

    for (int64_t k = std::__lg(max_depth); k > -1; --k) {
      if (dp_[vertex1][k] != dp_[vertex2][k]) {
        vertex1 = dp_[vertex1][k];
        vertex2 = dp_[vertex2][k];
      }
    }
    vertex1 = dp_[vertex1][0];

    result += 2 * (std::min(depth[from], depth[to]) - depth[vertex1]);

    return result;
  }

 private:
  std::vector<std::vector<size_t>> dp_;
};

void Solution() {
  size_t vert_amount;
  std::cin >> vert_amount;

  Graph graph(vert_amount);

  for (size_t i = 0; i < vert_amount - 1; ++i) {
    size_t first;
    size_t second;
    std::cin >> first >> second;
    graph.AddEdge(first - 1, second - 1);
  }

  size_t request_amount;
  std::cin >> request_amount;

  DepthDFSVisitor<Graph<size_t>> visitor;
  DFS(graph, 0, visitor);

  std::vector<size_t> parents(graph.GetVertexCount());
  std::vector<size_t> depth(graph.GetVertexCount());
  for (size_t i = 0; i < parents.size(); ++i) {
    parents[i] = visitor.GetParent(i);
    depth[i] = visitor.GetDepth(i);
  }

  LCA<Graph<size_t>> lca(graph, parents, visitor.GetMaxDepth());

  for (size_t i = 0; i < request_amount; ++i) {
    size_t from;
    size_t to;
    std::cin >> from >> to;
    std::cout << lca.GetDist(from - 1, to - 1, depth, visitor.GetMaxDepth())
              << '\n';
  }
}

int main() { Solution(); }
