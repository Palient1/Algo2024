#include <cstdint>
#include <iostream>
#include <set>
#include <stack>
#include <span>
#include <map>
#include <vector>

enum Colors { White, Gray };

template<typename Vertex, typename Edge>
class AbstractGraph {
 public:
  virtual ~AbstractGraph() = default;
  virtual size_t GetVertexCount() const = 0;
  virtual size_t GetEdgeCount() const = 0;
  virtual std::span<const Vertex> GetNeighbors(const Vertex&) const = 0;
};

template <typename Vertex, typename Edge = std::pair<Vertex, Vertex>>
class Graph : public AbstractGraph<Vertex, Edge> {
  std::map<Vertex, std::vector<Vertex>> adjacency_;
  size_t edge_count_ = 0;
  size_t vert_count_ = 0;

 public:
  Graph() = default;
  explicit Graph(const size_t& vert_amount) : vert_count_(vert_amount) {}

  void AddNeighbour(const Vertex& v1, const Vertex& v2) {
    adjacency_[v1].push_back(v2);
    adjacency_[v2].push_back(v1);
    ++edge_count_;
  }

  size_t GetVertexCount() const override {
    return vert_count_;
  }

  size_t GetEdgeCount() const override {
    return edge_count_;
  }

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
  virtual void FinishVertex(const Vertex&) = 0;
  virtual void ExamineEdge(const Edge&) = 0;
  virtual bool IsVisited(const Vertex&) const = 0;
};

template <typename Vertex, typename Edge = std::pair<Vertex, Vertex>>
class Visitor : public AbstractVisitor<Vertex, Edge> {
  std::map<Vertex, Colors> colors_;
  std::vector<std::vector<Vertex>> components_;

 public:

  void DiscoverVertex(const Vertex& vertex) override {
    colors_[vertex] = Gray;
    components_.back().push_back(vertex);
  }

  void FinishVertex(const Vertex& vert) override {}

  void ExamineEdge(const Edge& edge) override {}

  void StartNewComponent() {
    components_.emplace_back();
  }

  bool IsVisited(const Vertex& vertex) const override {
    return colors_.contains(vertex) && colors_.at(vertex) == Gray;
  }

  const std::vector<std::vector<Vertex>>& GetComponents() const {
    return components_;
  }
};

template <typename Vertex, typename Edge>
void DFS(const AbstractGraph<Vertex, Edge>& graph, const Vertex& start, AbstractVisitor<Vertex, Edge>& visitor) {
  std::stack<Vertex> stack;
  stack.push(start);

  while (!stack.empty()) {
    Vertex vert = stack.top();
    stack.pop();

    if (!visitor.IsVisited(vert)) {
      visitor.DiscoverVertex(vert);
      for (const Vertex& neighbor : graph.GetNeighbors(vert)) {
        if (!visitor.IsVisited(neighbor)) {
          stack.push(neighbor);
        }
      }
    }
  }
}

std::vector<std::vector<int64_t>> Solution(Graph<int64_t>& graph) {
  Visitor<int64_t> visitor;

  for (int64_t root = 0; root < graph.GetVertexCount(); ++root) {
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
  for (int64_t i = 0; i < edges; ++i) {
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
  Graph<int64_t> graph;
  Input(graph);

  std::vector<std::vector<int64_t>> result = Solution(graph);
  Output(result);
}
