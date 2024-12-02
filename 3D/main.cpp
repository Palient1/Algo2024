#include <iostream>
#include <memory>
#include <string>

struct Node {
  int64_t key;
  int64_t priority;
  uint64_t size;
  std::shared_ptr<Node> left;
  std::shared_ptr<Node> right;

  explicit Node(const int64_t& key)
      : key(key), priority(rand()), size(1), left(nullptr), right(nullptr) {}
};

class Treap {
 private:
  std::shared_ptr<Node> root_;

  static uint64_t GetSize(std::shared_ptr<Node> node) {
    return node ? node->size : 0;
  }

  static void UpdateSize(std::shared_ptr<Node> node) {
    if (node != nullptr) {
      node->size = GetSize(node->left) + GetSize(node->right) + 1;
    }
  }

  void Split(std::shared_ptr<Node> node, const int64_t& key,
             std::shared_ptr<Node>& left, std::shared_ptr<Node>& right) {
    if (node == nullptr) {
      left = nullptr;
      right = nullptr;
    } else if (key > node->key) {
      Split(node->right, key, node->right, right);
      left = node;
    } else {
      Split(node->left, key, left, node->left);
      right = node;
    }
    UpdateSize(node);
  }

  std::shared_ptr<Node> Merge(std::shared_ptr<Node> left,
                              std::shared_ptr<Node> right) {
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

  std::shared_ptr<Node> Insert(std::shared_ptr<Node> node, const int64_t& key) {
    std::shared_ptr<Node> new_node = std::make_shared<Node>(key);
    std::shared_ptr<Node> left;
    std::shared_ptr<Node> right;
    Split(node, key, left, right);
    return Merge(Merge(left, new_node), right);
  }

  std::shared_ptr<Node> Erase(std::shared_ptr<Node> node, const int64_t& key) {
    std::shared_ptr<Node> left;
    std::shared_ptr<Node> mid;
    std::shared_ptr<Node> right;
    Split(node, key, left, mid);
    Split(mid, key + 1, mid, right);
    return Merge(left, right);
  }

  static bool Exists(std::shared_ptr<Node> node, const int64_t& key) {
    while (node != nullptr) {
      if (node->key == key) {
        return true;
      }
      node = (key < node->key) ? node->left : node->right;
    }
    return false;
  }

  static int64_t Next(std::shared_ptr<Node> node, const int64_t& key) {
    int64_t result = INT64_MAX;
    while (node != nullptr) {
      if (node->key > key) {
        result = node->key;
        node = node->left;
      } else {
        node = node->right;
      }
    }
    return result;
  }

  static int64_t Prev(std::shared_ptr<Node> node, const int64_t& key) {
    int64_t result = INT64_MIN;
    while (node != nullptr) {
      if (node->key < key) {
        result = node->key;
        node = node->right;
      } else {
        node = node->left;
      }
    }
    return result;
  }

  int64_t Kth(std::shared_ptr<Node> node, const int64_t& index) const {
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

 public:
  Treap() : root_(nullptr) {}

  void Insert(const int64_t& key) {
    if (!Exists(root_, key)) {
      root_ = Insert(root_, key);
    }
  }

  void Erase(const int64_t& key) {
    if (Exists(root_, key)) {
      root_ = Erase(root_, key);
    }
  }

  [[nodiscard]] bool Exists(const int64_t& key) const {
    return Exists(root_, key);
  }

  [[nodiscard]] int64_t Next(const int64_t& key) const {
    int64_t result = Next(root_, key);
    return (result == INT64_MAX) ? INT64_MIN : result;
  }

  [[nodiscard]] int64_t Prev(const int64_t& key) const {
    int64_t result = Prev(root_, key);
    return (result == INT64_MIN) ? INT64_MAX : result;
  }

  [[nodiscard]] int64_t Kth(const int64_t& index) const {
    return Kth(root_, index);
  }
};

void Solver() {
  Treap treap;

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
