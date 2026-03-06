#include <algorithm>
#include <cstdint>
#include <iostream>
#include <map>
#include <set>
#include <span>
#include <stack>
#include <vector>

enum Colors { White, Gray, Black };

template <typename Vertex, typename Edge>
class AbstractGraph {
 public:
  virtual ~AbstractGraph() = default;
  virtual size_t GetVertexCount() const = 0;
  virtual size_t GetEdgeCount() const = 0;
  virtual std::span<const Vertex> GetNeighbors(const Vertex&) const = 0;
};

template <typename Vertex, typename Edge = std::pair<Vertex, Vertex>>
class DirectedGraph : public AbstractGraph<Vertex, Edge> {
  std::map<Vertex, std::vector<Vertex>> adjacency_;
  size_t edge_count_ = 0;
  size_t vert_count_ = 0;

 public:
  DirectedGraph() = default;
  explicit DirectedGraph(const size_t& vert_amount)
      : vert_count_(vert_amount) {}

  void AddNeighbour(const Vertex& v1, const Vertex& v2) {
    adjacency_[v1].push_back(v2);
    ++edge_count_;
  }

  size_t GetVertexCount() const override { return vert_count_; }

  size_t GetEdgeCount() const override { return edge_count_; }

  std::span<const Vertex> GetNeighbors(const Vertex& vertex) const override {
    static std::vector<Vertex> empty;
    auto it = adjacency_.find(vertex);
    return it != adjacency_.end() ? std::span(it->second) : std::span(empty);
  }
};

template <typename Vertex, typename Edge>
class AbstractVisitor {
 public:
  virtual ~AbstractVisitor() = default;
  virtual void DiscoverVertex(const Vertex&) = 0;
  virtual bool IsVisited(const Vertex&) const = 0;
};

template <typename Vertex, typename Edge = std::pair<Vertex, Vertex>>
class TopSortVisitor : public AbstractVisitor<Vertex, Edge> {
  std::map<Vertex, Colors> colors_;
  std::vector<Vertex> order_;

 public:
  void DiscoverVertex(const Vertex& vertex) override {
    if (colors_[vertex] == Gray) {
      colors_[vertex] = Black;
      order_.push_back(vertex);
    }
    if (colors_[vertex] == White) {
      colors_[vertex] = Gray;
    }
  }

  bool IsVisited(const Vertex& vertex) const override {
    return colors_.contains(vertex) && colors_.at(vertex) != White;
  }

  std::vector<Vertex> GetOrder() const { return order_; }
};

template <typename Vertex, typename Edge = std::pair<Vertex, Vertex>>
class SCCVisitor : public AbstractVisitor<Vertex, Edge> {
  std::map<Vertex, Colors> colors_;
  std::vector<std::vector<Vertex>> components_;

 public:
  void DiscoverVertex(const Vertex& vertex) override {
    if (colors_[vertex] == Gray) {
      colors_[vertex] = Black;
    }
    if (colors_[vertex] == White) {
      colors_[vertex] = Gray;
      components_.back().push_back(vertex);
    }
  }

  bool IsVisited(const Vertex& vertex) const override {
    return colors_.contains(vertex) && colors_.at(vertex) != White;
  }

  void StartNewComponent() { components_.emplace_back(); }

  std::vector<std::vector<Vertex>> GetComponents() const { return components_; }
};

template <typename Vertex, typename Edge>
void DFS(const AbstractGraph<Vertex, Edge>& graph, const Vertex& start,
         AbstractVisitor<Vertex, Edge>& visitor) {
  std::stack<Vertex> stack;
  stack.push(start);

  while (!stack.empty()) {
    Vertex vert = stack.top();
    stack.pop();

    visitor.DiscoverVertex(vert);
    if (!visitor.IsVisited(vert)) {
      for (const Vertex& child : graph.GetNeighbors(vert)) {
        if (!visitor.IsVisited(child)) {
          stack.push(child);
          continue;
        }
      }
    }
  }
}

std::vector<std::vector<int64_t>> SCC(DirectedGraph<int64_t>& graph) {
  TopSortVisitor<int64_t> top_sort_visitor;
  for (int64_t root = 0; static_cast<size_t>(root) < graph.GetVertexCount();
       ++root) {
    if (!top_sort_visitor.IsVisited(root)) {
      DFS(graph, root, top_sort_visitor);
    }
  }

  std::vector<int64_t> order = top_sort_visitor.GetOrder();
  std::reverse(order.begin(), order.end());

  SCCVisitor<int64_t> scc_visitor;
  for (const int64_t& root : order) {
    if (!scc_visitor.IsVisited(root)) {
      scc_visitor.StartNewComponent();
      DFS(graph, root, scc_visitor);
    }
  }

  return scc_visitor.GetComponents();
}

void Input(DirectedGraph<int64_t>& graph) {
  int64_t vertex_amount;
  int64_t edges_amount;
  std::cin >> vertex_amount >> edges_amount;

  graph = DirectedGraph<int64_t>(vertex_amount);
  for (int64_t i = 0; i < edges_amount; ++i) {
    int64_t v1;
    int64_t v2;
    std::cin >> v1 >> v2;
    graph.AddNeighbour(v1 - 1, v2 - 1);
  }
}

void Output(const std::vector<std::vector<int64_t>>& result) {
  std::cout << result.size() << std::endl;
  for (const auto& component : result) {
    std::cout << component.size() << std::endl;
    for (const int64_t& vertex : component) {
      std::cout << vertex + 1 << ' ';
    }
    std::cout << std::endl;
  }
}

int main() {
  DirectedGraph<int64_t> graph;
  Input(graph);
  auto result = SCC(graph);
  Output(result);
  return 0;
}
