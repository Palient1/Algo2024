#include <cstdint>
#include <iostream>
#include <memory>

// With usage of https://habr.com/ru/articles/150732/

struct Node {
  int64_t data;
  std::shared_ptr<Node> left;
  std::shared_ptr<Node> right;
  int64_t height;
  Node(const int64_t& val)
      : data(val), left(nullptr), right(nullptr), height(1) {}
};

class AVL {
 private:
  std::shared_ptr<Node> root_;

  static int64_t Height(std::shared_ptr<Node> node) {
    return node != nullptr ? node->height : 0;
  }

  static int64_t GetBalance(std::shared_ptr<Node> node) {
    return node != nullptr ? Height(node->left) - Height(node->right) : 0;
  }

  static std::shared_ptr<Node> RightRotate(std::shared_ptr<Node> node1) {
    std::shared_ptr<Node> node2 = node1->left;
    std::shared_ptr<Node> node3 = node2->right;

    node2->right = node1;
    node1->left = node3;

    node1->height = std::max(Height(node1->left), Height(node1->right)) + 1;
    node2->height = std::max(Height(node2->left), Height(node2->right)) + 1;

    return node2;
  }

  static std::shared_ptr<Node> LeftRotate(std::shared_ptr<Node> node1) {
    std::shared_ptr<Node> node2 = node1->right;
    std::shared_ptr<Node> node3 = node2->left;

    node2->left = node1;
    node1->right = node3;

    node1->height = std::max(Height(node1->left), Height(node1->right)) + 1;
    node2->height = std::max(Height(node2->left), Height(node2->right)) + 1;

    return node2;
  }

  std::shared_ptr<Node> Insert(std::shared_ptr<Node> node, const int64_t& key) {
    if (node == nullptr) {
      return std::make_shared<Node>(key);
    }

    if (key < node->data) {
      node->left = Insert(node->left, key);
    } else if (key > node->data) {
      node->right = Insert(node->right, key);
    } else {
      return node;
    }

    node->height = 1 + std::max(Height(node->left), Height(node->right));

    int balance = GetBalance(node);

    if (balance > 1 && key < node->left->data) {
      return RightRotate(node);
    }

    if (balance < -1 && key > node->right->data) {
      return LeftRotate(node);
    }

    if (balance > 1 && key > node->left->data) {
      node->left = LeftRotate(node->left);
      return RightRotate(node);
    }

    if (balance < -1 && key < node->right->data) {
      node->right = RightRotate(node->right);
      return LeftRotate(node);
    }

    return node;
  }

  std::shared_ptr<Node> FindNext(std::shared_ptr<Node> node,
                                 const int64_t& value) {
    if (node == nullptr) {
      return nullptr;
    }
    if (node->data >= value) {
      std::shared_ptr<Node> left_result = FindNext(node->left, value);
      return (left_result != nullptr) ? left_result : node;
    }
    return FindNext(node->right, value);
  }

 public:
  AVL() : root_(nullptr) {}

  void Insert(const int64_t& key) {  root_ = Insert(root_, key); }

  int64_t Next(const int64_t& value) {
    std::shared_ptr<Node> result = FindNext(root_, value);
    return (result != nullptr) ? result->data : -1;
  }
};

void Solver() {
  const uint64_t kModulus = 1000000000LL;

  uint64_t request_amount;
  std::cin >> request_amount;

  AVL avl;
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
