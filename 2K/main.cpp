#include <stack>
#include <vector>
#include <optional>
#include <stdexcept>
#include <iostream>


// MinStack from
// https://gitlab.com/Wanaphi/mipt-aads-foreigners-2024-2025/-/blob/main/02_min_queue_/main.cpp?ref_type=heads

template <typename T>
class MinStack {
 public:
  MinStack() = default;

  void Push(const T& value) {
    data_.push_back(value);
    if (mins_.empty()) {
      mins_.push_back(value);
    } else {
      mins_.push_back(std::min(value, mins_.back()));
    }
  }

  void Pop() {
    data_.pop_back();
    mins_.pop_back();
  }

  bool Empty() const {
    return data_.empty();
  }

  int32_t Size() const {
    return static_cast<int32_t>(data_.size());
  }

  T GetMin() const {
    if (Empty()) {
      throw std::out_of_range("Queue is empty");
    }
    return mins_.back();
  }

  T GetTop() const {
    if (Empty()) {
      throw std::out_of_range("Queue is empty");
    }
    return data_.back();
  }

 private:
  std::vector<T> data_;
  std::vector<T> mins_;
};


template<typename T>
class MinQueue {
 private:
  MinStack<int> in_stack_;
  MinStack<int> out_stack_;

  void Shift() {
    while (!in_stack_.Empty()) {
      out_stack_.Push(in_stack_.GetTop());
      in_stack_.Pop();
    }
  }
 public:
  void Enqueue(const T& value) {
    in_stack_.Push(value);
  }

  T Dequeue() {
    if (out_stack_.Empty()) {
      if (in_stack_.Empty()) {
        throw std::out_of_range("Queue is empty");
      }
      Shift();
    }
    T result = out_stack_.GetTop();
    out_stack_.Pop();
    return result;
  }

  [[nodiscard]] T Front() {
    if (out_stack_.Empty()) {
      if (in_stack_.Empty()) {
        throw std::out_of_range("Queue is empty");
      }
      Shift();
    }
    return out_stack_.GetTop();
  }

  [[nodiscard]] bool IsEmpty() const {
    return in_stack_.Empty() && out_stack_.Empty();
  }

  T GetMin() const {
    if (out_stack_.Empty() && !in_stack_.Empty()) {
      return in_stack_.GetMin();
    }
    if (!out_stack_.Empty() && in_stack_.Empty()) {
      return out_stack_.GetMin();
    }
    return std::min(in_stack_.GetMin(), out_stack_.GetMin());
  }

  int32_t Size() {
    return static_cast<int32_t>(in_stack_.Size() + out_stack_.Size());
  }

  void Clear() {
    while (!out_stack_.Empty()) {
      out_stack_.Pop();
    }
    while (!in_stack_.Empty()) {
      in_stack_.Pop();
    }
  }
};

int main() {
  int request_amount;
  MinQueue<int64_t> min_queue;
  std::string request;
  std::cin >> request_amount;
  for (int i = 0; i < request_amount; ++i) {
    std::cin >> request;
    if (request == "enqueue") {
      int64_t value;
      std::cin >> value;
      min_queue.Enqueue(value);
      std::cout << "ok" << std::endl;
    } else if (request == "front") {
      int64_t value;
      try {
        value = min_queue.Front();
      } catch(...) {
        std::cout << "error" << std::endl;
        continue;
      }
      std::cout << value << std::endl;
    } else if (request == "dequeue") {
      int64_t value;
      try {
        value = min_queue.Dequeue();
      } catch(...) {
        std::cout << "error" << std::endl;
        continue;
      }
      std::cout << value << std::endl;
    } else if (request == "size") {
      int32_t value = min_queue.Size();
      std::cout << value << std::endl;
    } else if (request == "min") {
      int64_t value;
      try {
        value = min_queue.GetMin();
      } catch(...) {
        std::cout << "error" << std::endl;
        continue;
      }
      std::cout << value << std::endl;
    } else if (request == "clear") {
      min_queue.Clear();
      std::cout << "ok" << std::endl;
    }
  }
}
