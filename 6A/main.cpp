#include <iostream>
#include <map>
#include <queue>
#include <span>
#include <vector>

const size_t kINF = 2009000999;

template <typename Vertex = size_t, typename Weight = size_t>
struct Edge {
  Vertex from;
  Vertex to;
  Weight weight;

  Edge(const Vertex& from, const Vertex& to, const Weight& weight)
      : from(from), to(to), weight(weight) {}

  Weight GetWeight() const { return weight; }
};

template <typename Vertex = size_t,
          template <typename, typename> typename Edge = Edge,
          typename Weight = size_t>
class AbstractGraph {
 public:
  using VertexT = Vertex;
  using EdgeT = Edge<VertexT, Weight>;

  virtual ~AbstractGraph() = default;
  virtual size_t GetVertexCount() const = 0;
  virtual size_t GetEdgeCount() const = 0;
  virtual std::span<const EdgeT> GetNeighbors(const size_t&) const = 0;
};

template <typename Vertex = size_t,
          template <typename, typename> typename Edge = Edge,
          typename Weight = size_t>
class Graph : public AbstractGraph<Vertex, Edge> {
 public:
  using VertexT = typename AbstractGraph<Vertex, Edge, Weight>::VertexT;
  using EdgeT = typename AbstractGraph<Vertex, Edge, Weight>::EdgeT;
  using WeightT = Weight;

  Graph() = default;
  explicit Graph(const size_t& vert_amount) : vert_count_(vert_amount) {}

  void AddEdge(const VertexT& from, const VertexT& to, const WeightT& weight) {
    adjacency_[from].emplace_back(from, to, weight);
    adjacency_[to].emplace_back(to, from, weight);
    ++edge_count_;
  }

  size_t GetVertexCount() const override { return vert_count_; }

  size_t GetEdgeCount() const override { return edge_count_; }

  std::span<const EdgeT> GetNeighbors(const VertexT& vertex) const override {
    return std::span<const EdgeT>(adjacency_[vertex]);
  }

 private:
  std::vector<std::vector<EdgeT>> adjacency_;
  size_t edge_count_ = 0;
  size_t vert_count_ = 0;
};

class AbstractVisitor {
 public:
  virtual void DiscoverEdge(const size_t&, const size_t&, const size_t&) = 0;
  virtual void SetStart(const size_t&) = 0;
};

template <typename Vertex = size_t>
class DijkstraVisitor : public AbstractVisitor {
 public:
  explicit DijkstraVisitor(const size_t& vertex_count)
      : dist_(vertex_count, kINF) {}

  void DiscoverEdge(const Vertex& from, const Vertex& to,
                    const size_t& weight) {
    if (dist_[to] > dist_[from] + weight) {
      dist_[to] = dist_[from] + weight;
      pq_.emplace(dist_[to], to);
    }
  }

  void SetStart(const Vertex& start) {
    dist_[start] = 0;
    pq_.emplace(0, start);
  }

  const std::vector<size_t>& GetDistances() const { return dist_; }

 private:
  std::priority_queue<std::pair<size_t, Vertex>,
                      std::vector<std::pair<size_t, Vertex>>, std::greater<>>
      pq_;
  std::vector<size_t> dist_;

  template <typename Graph, typename Visitor>
  friend void Dijkstra(const Graph&, const Graph::VertexT&, Visitor&);
};

template <typename Graph, typename Visitor>
void Dijkstra(const Graph& graph, const typename Graph::VertexT& start,
              Visitor& visitor) {
  visitor.SetStart(start);

  while (!visitor.pq_.empty()) {
    auto [cur_dist, vertex] = visitor.pq_.top();
    visitor.pq_.pop();

    if (cur_dist > visitor.dist_[vertex]) {
      continue;
    }

    for (const auto& edge : graph.GetNeighbors(vertex)) {
      visitor.DiscoverEdge(vertex, edge.to, edge.GetWeight());
    }
  }
}

void Solution() {
  size_t maps;
  std::cin >> maps;

  for (size_t _ = 0; _ < maps; ++_) {
    size_t verts;
    size_t edges;
    std::cin >> verts >> edges;

    Graph<size_t> graph(verts);
    for (size_t i = 0; i < edges; ++i) {
      size_t from;
      size_t to;
      size_t weight;
      std::cin >> from >> to >> weight;
      graph.AddEdge(from, to, weight);
    }

    size_t start;
    std::cin >> start;

    DijkstraVisitor<size_t> visitor(verts);
    Dijkstra(graph, start, visitor);

    for (size_t dist : visitor.GetDistances()) {
      std::cout << (dist == kINF ? kINF : dist) << " ";
    }
    std::cout << "\n";
  }
}

int main() { Solution(); }
