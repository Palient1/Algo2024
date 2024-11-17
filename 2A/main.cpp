#include <cstdint>
#include <iostream>
#include <unordered_map>
#include <vector>

class Heap {
 private:
  // Request index, value
  std::vector<std::pair<int32_t, int64_t>> values_;

  // Request index, index in vector
  std::unordered_map<int32_t, int32_t> request_map_;

  int32_t current_request_;

  void SiftUp(const int32_t& index) {
    if (index == 0) {
      return;
    }
    int32_t parent_index = (index - 1) / 2;
    std::pair<int32_t, int64_t>& parent = values_[parent_index];
    std::pair<int32_t, int64_t>& current = values_[index];

    if (parent.second > current.second) {
      std::swap(request_map_[parent.first], request_map_[current.first]);
      std::swap(parent, current);

      SiftUp(parent_index);
    }
  }

  void SiftDown(const int32_t& index) {
    if (2 * index + 1 >= static_cast<int32_t>(values_.size())) {
      return;
    }

    int32_t child_index = 2 * index + 1;

    if (child_index + 1 < static_cast<int32_t>(values_.size()) &&
        (values_[child_index + 1].second < values_[child_index].second)) {
      child_index += 1;
    }
    std::pair<int32_t, int64_t>& child = values_[child_index];
    std::pair<int32_t, int64_t>& current = values_[index];

    if (child.second < current.second) {
      std::swap(request_map_[child.first], request_map_[current.first]);
      std::swap(child, current);
      SiftDown(child_index);
    }
  }

 public:
  Heap() : current_request_(0) {}

  void Insert(const int64_t& element) {
    values_.push_back({current_request_, element});
    request_map_[current_request_] = values_.size() - 1;
    SiftUp(values_.size() - 1);

    ++current_request_;
  }

  int64_t GetMin() {
    ++current_request_;
    return values_[0].second;
  }

  void ExtractMin() {
    std::swap(values_[0], values_.back());
    std::swap(request_map_[values_[0].first],
              request_map_[values_.back().first]);
    request_map_.erase(request_map_.find(values_.back().first));
    values_.pop_back();
    SiftDown(0);
    ++current_request_;
  }

  void DecreaseKey(const int32_t& request, const uint64_t& delta) {
    values_[request_map_[request]].second -= delta;
    SiftUp(request_map_[request]);
    ++current_request_;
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
