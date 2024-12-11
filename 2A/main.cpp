#include <cstdint>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

template <typename T, typename Comparator = std::less<T>>
class Heap {
 private:
  // Request index, value
  std::vector<std::pair<uint32_t, T>> values_;

  // requests_[i] stores index of element added in i'th request
  std::vector<uint32_t> requests_;

  uint32_t current_request_;
  Comparator comparator_;

  void SiftUp(const uint32_t kIndex) {
    if (kIndex == 0) {
      return;
    }
    uint32_t parent_index = (kIndex - 1) / 2;
    std::pair<uint32_t, T>& parent = values_[parent_index];
    std::pair<uint32_t, T>& current = values_[kIndex];

    if (comparator_(current.second, parent.second)) {
      std::swap(parent, current);
      SiftUp(parent_index);
    }
  }

  void SiftDown(const uint32_t kIndex) {
    if (2 * kIndex + 1 >= static_cast<uint32_t>(values_.size())) {
      return;
    }

    uint32_t child_index = 2 * kIndex + 1;

    if (child_index + 1 < static_cast<uint32_t>(values_.size()) &&
        comparator_(values_[child_index + 1].second,
                    values_[child_index].second)) {
      child_index += 1;
    }
    std::pair<uint32_t, T>& child = values_[child_index];
    std::pair<uint32_t, T>& current = values_[kIndex];

    if (comparator_(child.second, current.second)) {
      std::swap(child, current);
      SiftDown(child_index);
    }
  }

 public:
  Heap() = default;

  void Insert(const T& element) {
    values_.push_back({current_request_, element});
    requests_.push_back(values_.size() - 1);
    SiftUp(values_.size() - 1);
    ++current_request_;
  }

  T GetMin() {
    ++current_request_;
    return values_[0].second;
  }

  void ExtractMin() {
    std::swap(values_[0], values_.back());
    requests_[values_[0].first] = values_.size() - 1;
    requests_.pop_back();
    values_.pop_back();
    SiftDown(0);
    ++current_request_;
  }

  void DecreaseKey(const uint32_t kRequest, const T& delta) {
    uint32_t value_index = requests_[kRequest];
    values_[value_index].second -= delta;
    SiftUp(value_index);
    ++current_request_;
  }
};

void Solver() {
  uint32_t request_amount;
  Heap<int64_t> heap;
  std::string request;
  std::cin >> request_amount;
  for (uint32_t i = 0; i < request_amount; ++i) {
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
      uint32_t request_num;
      int64_t delta;
      std::cin >> request_num >> delta;
      heap.DecreaseKey(request_num - 1, delta);
    }
  }
}

int main() { Solver(); }
