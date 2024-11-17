#include <vector>
#include <unordered_map>
#include <cstdint>
#include <iostream>

class Heap {
 private:

  // Request index, value
  std::vector<std::pair<int32_t, int64_t>> values;

  // Request index, index in vector
  std::unordered_map<int32_t, int32_t> request_map;

  int32_t current_request;

  void SiftUp(const int32_t& index) {
    if (index == 0) {
      return;
    }
    int32_t parent_index = (index - 1) / 2;
    std::pair<int32_t, int64_t>& parent = values[parent_index];
    std::pair<int32_t, int64_t>& current = values[index];

    if (parent.second > current.second) {
      std::swap(request_map[parent.first], request_map[current.first]);
      std::swap(parent, current);

      SiftUp(parent_index);
    }
  }

  void SiftDown(const int32_t& index) {
    if (2 * index + 1>= values.size()) {
      return;
    }

    int32_t child_index = 2 * index + 1;

    if (child_index + 1 < values.size() && (values[child_index + 1].second < values[child_index].second)) {
      child_index += 1;
    }
    std::pair<int32_t, int64_t>& child = values[child_index];
    std::pair<int32_t, int64_t>& current = values[index];


    if (child.second < current.second) {
      std::swap(request_map[child.first], request_map[current.first]);
      std::swap(child, current);
      SiftDown(child_index);
    }
  }

 public:
  Heap() : current_request(0) {}

  void Insert(const int64_t& element) {
    values.push_back({current_request, element});
    request_map[current_request] = values.size() - 1;
    SiftUp(values.size() - 1);

    ++current_request;
  }

  int64_t GetMin() {
    ++current_request;
    return values[0].second;
  }

  void ExtractMin() {
    std::swap(values[0], values.back());
    std::swap(request_map[values[0].first], request_map[values.back().first]);
    request_map.erase(request_map.find(values.back().first));
    values.pop_back();
    SiftDown(0);
    ++current_request;
  }

  void DecreaseKey(const int32_t& request, const uint64_t& delta) {
    values[request_map[request]].second -= delta;
    SiftUp(request_map[request]);
    ++current_request;
  }
};

int32_t main() {
  int32_t request_amount;
  Heap heap;
  std::string request;
  std::cin >> request_amount;
  for (int32_t i = 0; i < request_amount; ++i) {
    std::cin >> request;
    if (request == "insert") {
      int64_t x;
      std::cin >> x;
      heap.Insert(x);
    } else if (request == "getMin") {
      int64_t x = heap.GetMin();
      std::cout << x << std::endl;
    } else if (request == "extractMin") {
      heap.ExtractMin();
    } else if (request == "decreaseKey") {
      int32_t request_num;
      uint64_t delta;
      std::cin >> request_num >> delta;
      heap.DecreaseKey(request_num - 1, delta);
    }
  }
}
