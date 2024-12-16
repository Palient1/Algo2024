#include <iostream>
#include <limits>
#include <memory>
#include <random>
#include <string>

namespace RandomGenerator {
std::mt19937_64 generator(std::random_device{}());
std::uniform_int_distribution<int64_t> distribution(
    std::numeric_limits<int64_t>::min(), std::numeric_limits<int64_t>::max());

int64_t GeneratePriority() { return distribution(generator); }
}  // namespace RandomGenerator

template <typename T>
struct Node;

template <typename T>
using NodePtr = std::shared_ptr<Node<T>>;

template <typename T>
struct Node {
  T key;
  int64_t priority;
  uint64_t size;
  NodePtr<T> left;
  NodePtr<T> right;

  explicit Node(const T& key)
      : key(key),
        priority(RandomGenerator::GeneratePriority()),
        size(1),
        left(nullptr),
        right(nullptr) {}
};

template <typename T, typename Comparator = std::less<T>>
class Treap {
 public:
  Treap() : root_(nullptr) {}

  void Insert(const T& key) {
    if (!Exists(root_, key)) {
      root_ = Insert(root_, key);
    }
  }

  void Erase(const T& key) {
    if (Exists(root_, key)) {
      root_ = Erase(root_, key);
    }
  }

  bool Exists(const T& key) const { return Exists(root_, key); }

  T Next(const T& key) const {
    T result = Next(root_, key);
    return (result == std::numeric_limits<T>::max())
               ? std::numeric_limits<T>::min()
               : result;
  }

  T Prev(const T& key) const {
    T result = Prev(root_, key);
    return (result == std::numeric_limits<T>::min())
               ? std::numeric_limits<T>::max()
               : result;
  }

  T Kth(const T& index) const { return Kth(root_, index); }

 private:
  NodePtr<T> root_;
  Comparator comparator_;

  static uint64_t GetSize(NodePtr<T> node) { return node ? node->size : 0; }

  static void UpdateSize(NodePtr<T> node) {
    if (node != nullptr) {
      node->size = GetSize(node->left) + GetSize(node->right) + 1;
    }
  }

  void Split(NodePtr<T> node, const T& key, NodePtr<T>& left,
             NodePtr<T>& right) {
    if (node == nullptr) {
      left = nullptr;
      right = nullptr;
    } else if (!comparator_(key, node->key)) {
      Split(node->right, key, node->right, right);
      left = node;
    } else {
      Split(node->left, key, left, node->left);
      right = node;
    }
    UpdateSize(node);
  }

  NodePtr<T> Merge(NodePtr<T> left, NodePtr<T> right) {
    if (left == nullptr || right == nullptr) {
      return (left == nullptr) ? left : right;
    }
    if (left->priority > right->priority) {
      left->right = Merge(left->right, right);
      UpdateSize(left);
      return left;
    }
    right->left = Merge(left, right->left);
    UpdateSize(right);
    return right;
  }

  NodePtr<T> Insert(NodePtr<T> node, const T& key) {
    NodePtr<T> new_node = std::make_shared<Node<T>>(key);
    NodePtr<T> left;
    NodePtr<T> right;
    Split(node, key, left, right);
    return Merge(Merge(left, new_node), right);
  }

  NodePtr<T> Erase(NodePtr<T> node, const T& key) {
    NodePtr<T> left;
    NodePtr<T> mid;
    NodePtr<T> right;
    Split(node, key, left, mid);
    Split(mid, key + 1, mid, right);
    return Merge(left, right);
  }

  bool Exists(NodePtr<T> node, const T& key) const {
    while (node != nullptr) {
      if (node->key == key) {
        return true;
      }
      node = comparator_(key, node->key) ? node->left : node->right;
    }
    return false;
  }

  T Next(NodePtr<T> node, const T& key) const {
    T result = std::numeric_limits<T>::max();
    while (node != nullptr) {
      if (!comparator_(node->key, key)) {
        result = node->key;
        node = node->left;
      } else {
        node = node->right;
      }
    }
    return result;
  }

  T Prev(NodePtr<T> node, const T& key) const {
    T result = std::numeric_limits<T>::min();
    while (node != nullptr) {
      if (comparator_(node->key, key)) {
        result = node->key;
        node = node->right;
      } else {
        node = node->left;
      }
    }
    return result;
  }

  T Kth(NodePtr<T> node, const T& index) const {
    if (node == nullptr || index < 0 ||
        index >= static_cast<int64_t>(GetSize(node))) {
      return INT64_MIN;
    }
    int64_t left_size = GetSize(node->left);
    if (index < left_size) {
      return Kth(node->left, index);
    }
    if (index == left_size) {
      return node->key;
    }
    return Kth(node->right, index - left_size - 1);
  }
};

void Solver() {
  Treap<int64_t> treap;

  std::string command;
  int64_t key;

  while (std::cin >> command) {
    if (command == "insert") {
      std::cin >> key;
      treap.Insert(key);
    } else if (command == "delete") {
      std::cin >> key;
      treap.Erase(key);
    } else if (command == "exists") {
      std::cin >> key;
      std::cout << (treap.Exists(key) ? "true" : "false") << '\n';
    } else if (command == "next") {
      std::cin >> key;
      int64_t result = treap.Next(key);
      std::cout << (result == INT64_MIN ? "none" : std::to_string(result))
                << '\n';
    } else if (command == "prev") {
      std::cin >> key;
      int64_t result = treap.Prev(key);
      std::cout << (result == INT64_MAX ? "none" : std::to_string(result))
                << '\n';
    } else if (command == "kth") {
      std::cin >> key;
      int64_t result = treap.Kth(key);
      std::cout << (result == INT64_MIN ? "none" : std::to_string(result))
                << '\n';
    }
  }
}

int main() { Solver(); }
