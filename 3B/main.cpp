#include <cstdint>
#include <iostream>
#include <memory>

// With usage of https://habr.com/ru/articles/150732/

template <typename T>
struct Node;

template<typename T>
using NodePtr = std::shared_ptr<Node<T>>;

template <typename T>
struct Node {
  T data;
  std::shared_ptr<Node> left;
  std::shared_ptr<Node> right;
  size_t height;
  Node(const T& val) : data(val), left(nullptr), right(nullptr), height(1) {}
};

template <typename T, typename Comparator = std::less<T>>
class AVL {
 public:
  AVL() : root_(nullptr) {}

  void Insert(const T& key) { root_ = Insert(root_, key); }

  T Next(const T& value) {
    NodePtr<T> result = FindNext(root_, value);
    return (result != nullptr) ? result->data : -1;
  }

 private:
  NodePtr<T> root_;
  Comparator comparator_;

  static size_t Height(NodePtr<T> node) {
    return node != nullptr ? node->height : 0;
  }

  static int64_t GetBalance(NodePtr<T> node) {
    return node != nullptr ? Height(node->left) - Height(node->right) : 0;
  }

  static NodePtr<T> RightRotate(NodePtr<T> node1) {
    NodePtr<T> node2 = node1->left;
    NodePtr<T> node3 = node2->right;

    node2->right = node1;
    node1->left = node3;

    node1->height = std::max(Height(node1->left), Height(node1->right)) + 1;
    node2->height = std::max(Height(node2->left), Height(node2->right)) + 1;

    return node2;
  }

  static NodePtr<T> LeftRotate(NodePtr<T> node1) {
    NodePtr<T> node2 = node1->right;
    NodePtr<T> node3 = node2->left;

    node2->left = node1;
    node1->right = node3;

    node1->height = std::max(Height(node1->left), Height(node1->right)) + 1;
    node2->height = std::max(Height(node2->left), Height(node2->right)) + 1;

    return node2;
  }

  static NodePtr<T> BigLeftRotate(NodePtr<T> node) {
    node->right = RightRotate(node->right);
    return LeftRotate(node);
  }

  static NodePtr<T> BigRightRotate(
      NodePtr<T> node) {
    node->left = LeftRotate(node->left);
    return RightRotate(node);
  }

  NodePtr<T> Insert(NodePtr<T> node, const T& key) {
    if (node == nullptr) {
      return std::make_shared<Node<T>>(key);
    }

    if (comparator_(key, node->data)) {
      node->left = Insert(node->left, key);
    } else if (key == node->data) {
      return node;
    } else {
      node->right = Insert(node->right, key);
    }

    node->height = 1 + std::max(Height(node->left), Height(node->right));

    int64_t balance = GetBalance(node);

    if (balance > 1 && comparator_(key, node->left->data)) {
      return RightRotate(node);
    }

    if (balance < -1 && !comparator_(key, node->right->data)) {
      return LeftRotate(node);
    }

    if (balance > 1 && !comparator_(key, node->left->data)) {
      return BigRightRotate(node);
    }

    if (balance < -1 && comparator_(key, node->right->data)) {
      return BigLeftRotate(node);
    }

    return node;
  }

  NodePtr<T> FindNext(NodePtr<T> node, const T& value) {
    if (node == nullptr) {
      return nullptr;
    }
    if (node->data >= value) {
      NodePtr<T> left_result = FindNext(node->left, value);
      return (left_result != nullptr) ? left_result : node;
    }
    return FindNext(node->right, value);
  }
};

void Solver() {
  const uint64_t kModulus = 1000000000;

  uint64_t request_amount;
  std::cin >> request_amount;

  AVL<int64_t> avl;
  int64_t parameter = 0;
  for (uint64_t i = 0; i < request_amount; ++i) {
    char request;
    std::cin >> request;

    int64_t value;
    if (request == '+') {
      std::cin >> value;
      if (parameter != 0) {
        avl.Insert((value + parameter) % kModulus);
      } else {
        avl.Insert(value);
      }
      parameter = 0;
    } else if (request == '?') {
      std::cin >> value;
      parameter = avl.Next(value);
      std::cout << parameter << std::endl;
    }
  }
}

int main() { Solver(); }
