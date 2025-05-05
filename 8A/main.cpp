#include <algorithm>
#include <iostream>
#include <limits>
#include <map>
#include <stack>
#include <vector>

const int64_t kInf = std::numeric_limits<int64_t>::max();

enum Colors { White, Gray, Black };

template <typename Vertex = size_t>
struct AbstractEdge {
 public:
  AbstractEdge(const Vertex& from, const Vertex& to) : from_(from), to_(to) {}

  Vertex& GetStart() { return from_; }
  Vertex GetStart() const { return from_; }

  Vertex& GetTarget() { return to_; }
  Vertex GetTarget() const { return to_; }

 protected:
  Vertex from_;
  Vertex to_;
};

template <typename Vertex = size_t>
struct Edge : public AbstractEdge<Vertex> {
  using BaseClass = AbstractEdge<Vertex>;

  Edge(const Vertex& from, const Vertex& to, const int64_t& cap)
      : BaseClass(from, to), capacity_(cap) {}

  int64_t& GetCapacity() { return capacity_; }
  int64_t GetCapacity() const { return capacity_; }

  int64_t& GetFlow() { return flow_; }
  int64_t GetFlow() const { return flow_; }

 private:
  int64_t capacity_;
  int64_t flow_ = 0;
};

struct Weight {
 public:
  Weight(const int64_t& cap) : capacity_(cap), flow_(0) {}

 private:
  int64_t capacity_;
  int64_t flow_;
};

template <typename Vertex>
struct StackType {
 private:
  std::pair<Vertex, int64_t> data_;

 public:
  StackType(const Vertex& vert, const int64_t kFlow) : data_(vert, kFlow) {}

  Vertex& GetVertex() { return data_.first; }
  Vertex GetVertex() const { return data_.first; }

  int64_t GetMinFlow() const { return data_.second; }
  int64_t& GetMinFlow() { return data_.second; }
};

template <typename Vertex = size_t,
          template <typename> typename Edge = AbstractEdge>
class Graph {
 public:
  using VertexT = Vertex;
  using EdgeT = Edge<VertexT>;

  Graph(const size_t& vertex_count) : adjacency_(vertex_count) {}

  void AddEdge(const VertexT& from, const VertexT& to) {
    adjacency_[from].emplace_back(from, to);
    adjacency_[to].emplace_back(to, from);
  }

  std::vector<EdgeT>& GetEdges(const VertexT& vertex) {
    return adjacency_[vertex];
  }

  size_t GetVertexCount() const { return adjacency_.size(); }

 protected:
  std::vector<std::vector<EdgeT>> adjacency_;
};

template <typename Vertex = size_t, template <typename> typename Edge = Edge>
class Network : public Graph<Vertex, Edge> {
 public:
  using BaseClass = Graph<Vertex, Edge>;
  using VertexT = Vertex;
  using EdgeT = Edge<VertexT>;

  Network(const size_t& vertex_count) : BaseClass(vertex_count) {}

  void AddEdge(const VertexT& from, const VertexT& to, const int64_t& cap) {
    this->adjacency_[from].emplace_back(from, to, cap);
    this->adjacency_[to].emplace_back(to, from, 0);
  }
};

template <typename Vertex = size_t, template <typename> typename Edge = Edge>
class AbstractVisitor {
 public:
  using VertexT = Vertex;
  using EdgeT = Edge<VertexT>;
  using StackT = StackType<Vertex>;

  virtual ~AbstractVisitor() = default;
  virtual bool IsVisited(const VertexT&) const = 0;
  virtual void InitializeStack(std::stack<StackT>&, const VertexT&) const = 0;
  virtual void DiscoverVertex(const StackT& vertex) = 0;
  virtual void ExamineEdge(const EdgeT&) = 0;
  virtual void UpdateStack(std::stack<StackT>& stack,
                           const VertexT& vertex) const = 0;
  virtual bool WhileCondition(const std::stack<StackT>& stack) const = 0;
  virtual bool EdgeCondition(const EdgeT&) const = 0;
};

template <typename Vertex = size_t, template <typename> typename Edge = Edge>
class Visitor : public AbstractVisitor<Vertex> {
 private:
  std::map<Vertex, Colors> colors_;
  std::map<Vertex, Vertex> parents_;
  bool path_exists_ = false;
  size_t vertex_amount_ = 0;
  int64_t min_flow_ = kInf;

 public:
  using VertexT = Vertex;
  using EdgeT = Edge<VertexT>;
  using StackT = StackType<Vertex>;

  Visitor(const size_t& vertex_amount) : vertex_amount_(vertex_amount) {}

  void InitializeStack(std::stack<StackT>& stack,
                       const VertexT& start) const override {
    stack.push(StackT(start, std::numeric_limits<int64_t>::max()));
  }

  void DiscoverVertex(const StackT& vertex) override {
    colors_[vertex.GetVertex()] = Gray;
    if (vertex.GetVertex() == vertex_amount_ - 1) {
      min_flow_ = vertex.GetMinFlow();
      path_exists_ = true;
    }
  }

  void ExamineEdge(const EdgeT& edge) override {
    int64_t residual = edge.GetCapacity() - edge.GetFlow();
    min_flow_ = std::min(min_flow_, residual);
    parents_[edge.GetTarget()] = edge.GetStart();
  }

  void UpdateStack(std::stack<StackT>& stack,
                   const VertexT& vertex) const override {
    stack.push({vertex, min_flow_});
  }

  bool WhileCondition(const std::stack<StackT>& stack) const override {
    return !stack.empty() && !path_exists_;
  }

  bool EdgeCondition(const EdgeT& edge) const override {
    return !IsVisited(edge.GetTarget()) &&
           edge.GetFlow() < edge.GetCapacity() && !path_exists_;
  }

  bool IsVisited(const VertexT& vertex) const override {
    return colors_.contains(vertex) && colors_.at(vertex) == Gray;
  }

  bool PathExists() const { return path_exists_; }

  int64_t GetMinPathFlow() const { return min_flow_; }

  Vertex GetParent(const Vertex& vert) { return parents_[vert]; }
};

template <typename Network, typename Visitor>
void DFS(Network& network, const typename Network::VertexT& start,
         Visitor& visitor) {
  std::stack<typename Visitor::StackT> stack;
  visitor.InitializeStack(stack, start);

  while (visitor.WhileCondition(stack)) {
    typename Visitor::StackT current = stack.top();
    stack.pop();

    if (!visitor.IsVisited(current.GetVertex())) {
      visitor.DiscoverVertex(current);

      for (const typename Network::EdgeT& edge :
           network.GetEdges(current.GetVertex())) {
        if (visitor.EdgeCondition(edge)) {
          visitor.ExamineEdge(edge);
          visitor.UpdateStack(stack, edge.GetTarget());
        }
      }
    }
  }
}

template <typename Network>
int64_t FordFulkerson(Network& network, const typename Network::VertexT& start,
                      const typename Network::VertexT& finish) {
  int64_t max_flow = 0;

  while (true) {
    Visitor visitor(network.GetVertexCount());

    DFS(network, start, visitor);

    if (!visitor.PathExists()) {
      break;
    }

    max_flow += visitor.GetMinPathFlow();

    for (typename Network::VertexT vertex = finish; vertex != start;
         vertex = visitor.GetParent(vertex)) {
      typename Network::VertexT cur_parent = visitor.GetParent(vertex);
      for (typename Network::EdgeT& edge : network.GetEdges(cur_parent)) {
        if (edge.GetTarget() == vertex) {
          edge.GetFlow() += visitor.GetMinPathFlow();
          break;
        }
      }
      for (typename Network::EdgeT& edge : network.GetEdges(vertex)) {
        if (edge.GetTarget() == cur_parent) {
          edge.GetFlow() -= visitor.GetMinPathFlow();
          break;
        }
      }
    }
  }
  return max_flow;
}

int main() {
  size_t vertex_amount;
  size_t edge_amount;
  std::cin >> vertex_amount >> edge_amount;
  Network network(vertex_amount);

  for (size_t i = 0; i < edge_amount; ++i) {
    size_t from;
    size_t to;
    int64_t capacity;
    std::cin >> from >> to >> capacity;
    network.AddEdge(from - 1, to - 1, capacity);
  }

  std::cout << FordFulkerson(network, 0, vertex_amount - 1) << "\n";
}
