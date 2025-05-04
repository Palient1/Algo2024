#include <iostream>
#include <vector>
#include <limits>
#include <algorithm>

struct Edge {
  size_t from;
  size_t to;
  int64_t capacity;
  int64_t flow = 0;

  Edge(const size_t& from, const size_t& to, const int64_t& capacity)
      : from(from), to(to), capacity(capacity) {}
};

class Graph {
 public:
  Graph(size_t vertex_count) : adjacency_(vertex_count) {}

  void AddEdge(const size_t& from, const size_t& to, int64_t capacity) {
    adjacency_[from].emplace_back(from, to, capacity);
    adjacency_[to].emplace_back(to, from, 0); // Обратное ребро
  }

  std::vector<Edge>& GetEdges(const size_t& vertex) {
    return adjacency_[vertex];
  }

  size_t GetVertexCount() const {
    return adjacency_.size();
  }

 private:
  std::vector<std::vector<Edge>> adjacency_;
};

bool DFS(Graph& graph,
         const size_t& current,
         std::vector<bool>& visited,
         std::vector<size_t>& parent,
         int64_t& min_flow) {
  visited[current] = true;
  if (current == graph.GetVertexCount() - 1) {
    return true;
  }

  for (Edge& edge : graph.GetEdges(current)) {
    if (!visited[edge.to] && edge.flow < edge.capacity) {
      parent[edge.to] = current;
      int64_t residual = edge.capacity - edge.flow;
      int64_t new_min = std::min(min_flow, residual);
      if (DFS(graph, edge.to, visited, parent, new_min)) {
        min_flow = new_min;
        return true;
      }
    }
  }
  return false;
}

int64_t FordFulkerson(Graph& graph, const size_t& start, const size_t& finish) {
  int64_t max_flow = 0;
  size_t vertex_count = graph.GetVertexCount();
  std::vector<size_t> parent(vertex_count);
  std::vector<bool> visited(vertex_count);

  while (true) {
    std::fill(visited.begin(), visited.end(), false);
    int64_t min_flow = std::numeric_limits<int64_t>::max();

    if (!DFS(graph, start, visited, parent, min_flow)) {
      break;
    }

    max_flow += min_flow;

    for (size_t vertex = finish; vertex != start; vertex = parent[vertex]) {
      size_t cur_parent = parent[vertex];
      for (Edge& edge : graph.GetEdges(cur_parent)) {
        if (edge.to == vertex) {
          edge.flow += min_flow;
          break;
        }
      }
      for (Edge& edge : graph.GetEdges(vertex)) {
        if (edge.to == cur_parent) {
          edge.flow -= min_flow;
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
  Graph graph(vertex_amount);

  for (size_t i = 0; i < edge_amount; ++i) {
    size_t from;
    size_t to;
    int64_t capacity;
    std::cin >> from >> to >> capacity;
    graph.AddEdge(from - 1, to - 1, capacity);
  }

  std::cout << FordFulkerson(graph, 0, vertex_amount - 1) << "\n";
}
