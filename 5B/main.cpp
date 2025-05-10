#include <cstdint>
#include <iostream>
#include <map>
#include <set>
#include <span>
#include <stack>
#include <vector>

enum Colors { White, Gray, Black };

template <typename Vertex>
class Edge {
  Vertex GetStart() const { return data_.first; }
  Vertex GetTarget() const { return data_.second; }

 private:
  std::pair<Vertex, Vertex> data_;
};

template <typename Vertex = int64_t, template <typename> typename Edge = Edge>
class AbstractGraph {
 public:
  using VertexT = Vertex;
  using EdgeT = Edge<VertexT>;

  virtual ~AbstractGraph() = default;
  virtual size_t GetVertexCount() const = 0;
  virtual size_t GetEdgeCount() const = 0;
  virtual std::span<const Vertex> GetNeighbors(const Vertex&) const = 0;
};

template <typename Vertex = int64_t, template <typename> typename Edge = Edge>
class Graph : public AbstractGraph<Vertex, Edge> {
 public:
  using VertexT = typename AbstractGraph<Vertex, Edge>::VertexT;
  using EdgeT = typename AbstractGraph<Vertex, Edge>::EdgeT;

  Graph() = default;
  explicit Graph(const size_t& vert_amount) : vert_count_(vert_amount) {}

  void AddNeighbour(const VertexT& v1, const VertexT& v2) {
    adjacency_[v1].push_back(v2);
    adjacency_[v2].push_back(v1);
    ++edge_count_;
  }

  size_t GetVertexCount() const override { return vert_count_; }

  size_t GetEdgeCount() const override { return edge_count_; }

  std::span<const VertexT> GetNeighbors(const VertexT& vertex) const override {
    static std::vector<VertexT> empty;
    auto it = adjacency_.find(vertex);
    return it != adjacency_.end() ? std::span(it->second) : std::span(empty);
  }

 private:
  std::map<VertexT, std::vector<VertexT>> adjacency_;
  size_t edge_count_ = 0;
  size_t vert_count_ = 0;
};

template <typename Vertex>
class AbstractVisitor {
 public:
  virtual ~AbstractVisitor() = default;
  virtual void DiscoverVertex(const Vertex&) = 0;
  virtual bool IsVisited(const Vertex&) const = 0;
};

template <typename Vertex>
class Visitor : public AbstractVisitor<Vertex> {
  std::map<Vertex, Colors> colors_;
  std::vector<std::vector<Vertex>> components_;

 public:
  void DiscoverVertex(const Vertex& vertex) override {
    colors_[vertex] = Gray;
    components_.back().push_back(vertex);
  }

  void StartNewComponent() { components_.emplace_back(); }

  bool IsVisited(const Vertex& vertex) const override {
    return colors_.contains(vertex) && colors_.at(vertex) == Gray;
  }

  const std::vector<std::vector<Vertex>>& GetComponents() const {
    return components_;
  }
};

template <typename Graph, typename Visitor>
void DFS(const Graph& graph, const typename Graph::VertexT& start,
         Visitor& visitor) {
  std::stack<typename Graph::VertexT> stack;
  stack.push(start);

  while (!stack.empty()) {
    typename Graph::VertexT vert = stack.top();
    stack.pop();

    if (!visitor.IsVisited(vert)) {
      visitor.DiscoverVertex(vert);
      for (const typename Graph::VertexT& neighbor : graph.GetNeighbors(vert)) {
        if (!visitor.IsVisited(neighbor)) {
          stack.push(neighbor);
        }
      }
    }
  }
}

std::vector<std::vector<int64_t>> Solution(Graph<int64_t>& graph) {
  Visitor<int64_t> visitor;

  for (int64_t root = 0; static_cast<size_t>(root) < graph.GetVertexCount();
       ++root) {
    if (!visitor.IsVisited(root) || graph.GetNeighbors(root).empty()) {
      visitor.StartNewComponent();
      DFS(graph, root, visitor);
    }
  }

  return visitor.GetComponents();
}

size_t NotEmpty(const std::vector<std::vector<int64_t>>& vec) {
  size_t result = 0;
  for (const std::vector<int64_t>& el : vec) {
    if (!el.empty()) {
      ++result;
    }
  }
  return result;
}

void Input(Graph<int64_t>& graph) {
  size_t vertices;
  size_t edges;
  std::cin >> vertices >> edges;

  graph = Graph<int64_t>(vertices);
  for (size_t i = 0; i < edges; ++i) {
    int64_t v1;
    int64_t v2;
    std::cin >> v1 >> v2;
    graph.AddNeighbour(v1 - 1, v2 - 1);
  }
}

void Output(const std::vector<std::vector<int64_t>>& result) {
  std::cout << NotEmpty(result) << std::endl;
  for (const std::vector<int64_t>& vec : result) {
    if (!vec.empty()) {
      std::cout << vec.size() << std::endl;
      for (const int64_t& el : vec) {
        std::cout << el + 1 << ' ';
      }
      std::cout << std::endl;
    }
  }
}

int main() {
  Graph graph;
  Input(graph);

  std::vector<std::vector<int64_t>> result = Solution(graph);
  Output(result);
}
