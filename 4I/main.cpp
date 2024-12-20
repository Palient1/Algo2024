#include <algorithm>
#include <iostream>
#include <list>
#include <ranges>
#include <vector>

template <typename T, typename HashFn = std::hash<T>>
class HashTable {
 public:
  explicit HashTable() : hash_fn_(), size_(0), cap_(kDefaultSize) {
    vec_.resize(cap_);
  }

  bool Find(const T& value) {
    size_t index = hash_fn_(value) % cap_;
    if (std::ranges::any_of(vec_[index], [&value](const T& item) { return item == value; })) {
      return true;
    }
    return false;
  }

  void Add(const T& value) {
    if ((size_ + 1) > static_cast<size_t>(kRehashSize * cap_)) {
      Resize();
    }

    size_t index = hash_fn_(value) % cap_;
    for (const T& item : vec_[index]) {
      if (item == value) {
        return;
      }
    }
    vec_[index].push_back(value);
    ++size_;
  }

  void Remove(const T& value) {
    size_t index = hash_fn_(value) % cap_;
    std::list<T>& list = vec_[index];
    for (auto it = list.begin(); it != list.end(); ++it) {
      if (*it == value) {
        list.erase(it);
        --size_;
        return;
      }
    }
  }

 private:
  static const size_t kDefaultSize = 8;
  constexpr static const double kRehashSize = 0.75;

  HashFn hash_fn_;
  size_t size_;
  size_t cap_;
  std::vector<std::list<T>> vec_;

  void Resize() {
    size_t old_cap = cap_;
    cap_ *= 2;
    std::vector<std::list<T>> new_vec(cap_);

    for (size_t i = 0; i < old_cap; ++i) {
      for (const T& value : vec_[i]) {
        size_t new_index = hash_fn_(value) % cap_;
        new_vec[new_index].push_back(value);
      }
    }

    vec_ = std::move(new_vec);
  }
};

size_t Input() {
  size_t req_amount;
  std::cin >> req_amount;
  return req_amount;
}

void HandleRequests(HashTable<size_t>& ht, size_t request_amount) {
  for (size_t i = 0; i < request_amount; ++i) {
    char req;
    std::cin >> req;

    size_t value;
    std::cin >> value;

    if (req == '+') {
      ht.Add(value);
    } else if (req == '-') {
      ht.Remove(value);
    } else {
      if (ht.Find(value)) {
        std::cout << "YES" << std::endl;
      } else {
        std::cout << "NO" << std::endl;
      }
    }
  }
}

int main() {
  size_t request_amount = Input();

  HashTable<size_t> ht;

  HandleRequests(ht, request_amount);
}
