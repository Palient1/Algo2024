#include <algorithm>
#include <cstdint>
#include <iostream>
#include <map>
#include <vector>

// https://algorithmica.org/ru/matching

template <typename Vertex = size_t>
class Matching {
 public:
  Matching(const size_t& left, const size_t& right)
      : l_amount_(left), r_amount_(right), adj_(), cur_match_() {}

  void AddEdge(const Vertex& first, const Vertex& vertex) {
    adj_[first].push_back(vertex);
  }

  int64_t GetMaxMatch() {
    int64_t result = 0;
    std::map<Vertex, bool> used;
    Vertex vertex = {};

    for (size_t _ = 0; _ < l_amount_; ++_, ++vertex) {
      used.clear();
      if (DFS(vertex, used)) {
        ++result;
      }
    }
    return result;
  }

  std::vector<std::pair<Vertex, Vertex>> GetMatchEdges() {
    std::vector<std::pair<Vertex, Vertex>> result;

    Vertex vert = {};
    for (size_t _ = 0; _ < r_amount_; ++_, ++vert) {
      if (cur_match_.contains(vert)) {
        result.emplace_back(cur_match_[vert], vert);
      }
    }
    return result;
  }

 private:
  size_t l_amount_;
  size_t r_amount_;
  std::map<Vertex, std::vector<Vertex>> adj_;

  // Для каждой вершины R лежит сосед из L из паросочетания.
  std::map<Vertex, Vertex> cur_match_;

  bool DFS(const Vertex& second, std::map<Vertex, bool>& used) {
    // first from R, second from L

    if (used.contains(second)) {
      return false;
    }

    used[second] = true;
    for (const Vertex& first : adj_[second]) {
      if (!cur_match_.contains(first) || DFS(cur_match_[first], used)) {
        cur_match_[first] = second;
        return true;
      }
    }
    return false;
  }
};

void Solution() {
  size_t left;
  size_t right;
  std::cin >> left >> right;

  Matching matching(left, right);

  for (size_t first = 0; first < left; ++first) {
    size_t second;
    while (true) {
      std::cin >> second;
      if (second == 0) {
        break;
      }
      matching.AddEdge(first, second - 1);
    }
  }

  std::cout << matching.GetMaxMatch() << std::endl;

  auto edges = matching.GetMatchEdges();
  std::sort(edges.begin(), edges.end());

  for (const auto& edge : edges) {
    std::cout << edge.first + 1 << " " << edge.second + 1 << std::endl;
  }
}

int main() { Solution(); }
