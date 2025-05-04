#include <algorithm>
#include <cstdint>
#include <iostream>
#include <vector>

// https://algorithmica.org/ru/matching

class Matching {
 private:
  int64_t l_amount_;
  int64_t r_amount_;
  std::vector<std::vector<int64_t>> adj_;

  // Для каждой вершины R лежит сосед из L из паросочетания. Если такого нет, то
  // -1.
  std::vector<int64_t> cur_match_;

  bool DFS(const int64_t& second, std::vector<bool>& used) {
    // first from R, second from L

    if (used[second]) {
      return false;
    }

    used[second] = true;
    for (int64_t first : adj_[second]) {
      if (cur_match_[first] == -1 || DFS(cur_match_[first], used)) {
        cur_match_[first] = second;
        return true;
      }
    }
    return false;
  }

 public:
  Matching(const int64_t& left, const int64_t& right)
      : l_amount_(left), r_amount_(right), adj_(left), cur_match_(right, -1) {}

  void AddEdge(const int64_t& first, const int64_t& vertx) {
    adj_[first].push_back(vertx);
  }

  int64_t GetMaxMatch() {
    int64_t result = 0;
    std::vector<bool> used(l_amount_, false);

    for (int64_t vertx = 0; vertx < l_amount_; ++vertx) {
      fill(used.begin(), used.end(), false);
      if (DFS(vertx, used)) {
        ++result;
      }
    }
    return result;
  }

  std::vector<std::pair<int64_t, int64_t>> GetMatchEdges() const {
    std::vector<std::pair<int64_t, int64_t>> result;
    for (int64_t vert = 0; vert < r_amount_; ++vert) {
      if (cur_match_[vert] != -1) {
        result.emplace_back(cur_match_[vert], vert);
      }
    }
    return result;
  }
};

int main() {
  int64_t left;
  int64_t right;
  std::cin >> left >> right;

  Matching matching(left, right);

  for (int64_t first = 0; first < left; ++first) {
    int64_t second;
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
