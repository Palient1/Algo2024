#include <iostream>
#include <map>
#include <queue>
#include <span>
#include <vector>

const size_t kINF = 2009000999;

template <typename Vertex>
struct Edge {
  Vertex to;
  size_t weight;

  Edge(const Vertex& to, const size_t& weight) : to(to), weight(weight) {}

  size_t GetWeight() const { return weight; }
};

template <typename Vertex, typename Edge>
class Graph {
 public:
  Graph(const size_t& vertices) : adjacency_(vertices), vert_count_(vertices) {}

  void AddEdge(const Vertex& from, const Vertex& to, const size_t& weight) {
    adjacency_[from].emplace_back(to, weight);
    adjacency_[to].emplace_back(from, weight);
    ++edge_count_;
  }

  size_t GetVertexCount() const { return vert_count_; }

  size_t GetEdgeCount() const { return edge_count_; }

  std::span<const Edge> GetNeighbors(const size_t& vertex) const {
    return std::span<const Edge>(adjacency_[vertex]);
  }

 private:
  std::vector<std::vector<Edge>> adjacency_;
  size_t edge_count_ = 0;
  size_t vert_count_ = 0;
};

class AbstractVisitor {
 public:
  virtual void DiscoverEdge(const size_t&, const size_t&, const size_t&) = 0;
  virtual void FinishVertex(const size_t&) = 0;
  virtual void SetStart(const size_t&) = 0;
};

template <typename Vertex, typename Edge>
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

  void FinishVertex(const Vertex& vertex) {}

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

  template <typename V, typename E>
  friend void Dijkstra(const Graph<V, E>&, const V&, DijkstraVisitor<V, E>&);
};

template <typename Vertex, typename Edge>
void Dijkstra(const Graph<Vertex, Edge>& graph, const Vertex& start,
              DijkstraVisitor<Vertex, Edge>& visitor) {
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

    visitor.FinishVertex(vertex);
  }
}

void Solution() {
  size_t maps;
  std::cin >> maps;

  for (size_t _ = 0; _ < maps; ++_) {
    size_t verts;
    size_t edges;
    std::cin >> verts >> edges;

    Graph<size_t, Edge<size_t>> graph(verts);
    for (size_t i = 0; i < edges; ++i) {
      size_t from;
      size_t to;
      size_t weight;
      std::cin >> from >> to >> weight;
      graph.AddEdge(from, to, weight);
    }

    size_t start;
    std::cin >> start;

    DijkstraVisitor<size_t, Edge<size_t>> visitor(verts);
    Dijkstra(graph, start, visitor);

    for (size_t dist : visitor.GetDistances()) {
      std::cout << (dist == kINF ? kINF : dist) << " ";
    }
    std::cout << "\n";
  }
}

int main() { Solution(); }