#include <iostream>
#include <stack>
#include <vector>

// MinStack from
// https://gitlab.com/Wanaphi/mipt-aads-foreigners-2024-2025/-/blob/main/02_min_queue_/main.cpp?ref_type=heads

template <typename T, typename Comparator = std::less<T>>
class Stack {
 public:
  Stack() = default;

  void Push(const T& value) {
    data_.push_back(value);
    if (mins_.empty()) {
      mins_.push_back(value);
    } else {
      mins_.push_back(comparator_(value, mins_.back()) ? value : mins_.back());
    }
  }

  void Pop() {
    data_.pop_back();
    mins_.pop_back();
  }

  bool Empty() const { return data_.empty(); }

  size_t Size() const { return data_.size(); }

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
  Comparator comparator_;
};

template <typename T, typename Comparator = std::less<T>>
class Queue {
 private:
  Stack<T, Comparator> in_stack_;
  Stack<T, Comparator> out_stack_;
  Comparator comparator_;

  void Shift() {
    while (!in_stack_.Empty()) {
      out_stack_.Push(in_stack_.GetTop());
      in_stack_.Pop();
    }
  }

 public:
  void Enqueue(const T& value) { in_stack_.Push(value); }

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
    return comparator_(in_stack_.GetMin(), out_stack_.GetMin())
               ? in_stack_.GetMin()
               : out_stack_.GetMin();
  }

  size_t Size() const { return in_stack_.Size() + out_stack_.Size(); }

  void Clear() {
    while (!out_stack_.Empty()) {
      out_stack_.Pop();
    }
    while (!in_stack_.Empty()) {
      in_stack_.Pop();
    }
  }
};

void Solver() {
  size_t request_amount;
  Queue<int64_t> min_queue;
  std::string request;
  std::cin >> request_amount;
  for (size_t i = 0; i < request_amount; ++i) {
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
      } catch (...) {
        std::cout << "error" << std::endl;
        continue;
      }
      std::cout << value << std::endl;
    } else if (request == "dequeue") {
      int64_t value;
      try {
        value = min_queue.Dequeue();
      } catch (...) {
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
      } catch (...) {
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

int main() { Solver(); }
