#include <cstdint>
#include <iostream>
#include <set>
#include <stack>
#include <vector>

enum Colors {
  White,
  Gray
};

class Graph {
  std::vector<Colors> colors_;
  std::vector<std::set<int64_t>> vert_;

  void Dfs(std::stack<int64_t>& stack, std::vector<std::vector<int64_t>>& indexes) {
    while(!stack.empty()) {
      int64_t temp_root = stack.top();

      if (colors_[temp_root] == Gray) {
        stack.pop();
        continue;
      }

      colors_[temp_root] = Gray;
      indexes[indexes.size() - 1].push_back(temp_root + 1);

      for (int64_t child : vert_[temp_root]) {
        if (colors_[child] == White) {
          stack.push(child);
        }
      }
    }
  }

 public:
  Graph() = default;
  explicit Graph(const int64_t& amount) : colors_(amount, White),
                                          vert_(amount) {}

  void AddNeighbour(const int64_t& vert, const int64_t& neighbour) {
    vert_[vert].insert(neighbour);
    vert_[neighbour].insert(vert);
  }

  std::vector<std::vector<int64_t>> DFS() {
    if (vert_.size() == 1) {
      return {};
    }

    std::vector<std::vector<int64_t>> result;
    std::stack<int64_t> stack;

    for (int64_t root = 0; root < vert_.size(); ++root) {
      stack = {};
      stack.push(root);
      result.emplace_back();

       Dfs(stack, result);
    }
    return result;
  }
};

size_t NotEmpty(const std::vector<std::vector<int64_t>>& vec) {
  size_t result = 0;
  for (const std::vector<int64_t>& el : vec) {
    if (!el.empty()) {
      ++result;
    }
  }
  return result;
}

void Input(Graph& graph) {
  int64_t vertices;
  int64_t edges;
  std::cin >> vertices >> edges;

  graph = Graph(vertices);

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
        std::cout << el << ' ';
      }
      std::cout << std::endl;
    }
  }
}

int main() {
  Graph graph;

  Input(graph);

  std::vector<std::vector<int64_t>> result;
  result = graph.DFS();

  Output(result);
}