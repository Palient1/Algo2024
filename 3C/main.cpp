#include <iostream>
#include <memory>
#include <string>

struct Node {
 public:
  std::string key;
  std::string value;
  std::shared_ptr<Node> left;
  std::shared_ptr<Node> right;

  Node(const std::string& key, const std::string& value)
      : key(key), value(value), left(nullptr), right(nullptr) {}
};

class SplayTree {
 private:
  std::shared_ptr<Node> root_;

  static std::shared_ptr<Node> RotateRight(std::shared_ptr<Node> temp_root) {
    std::shared_ptr<Node> temp_node = temp_root->left;
    temp_root->left = temp_node->right;
    temp_node->right = temp_root;
    temp_root = temp_node;
    return temp_root;
  }

  static std::shared_ptr<Node> RotateLeft(std::shared_ptr<Node> temp_root) {
    std::shared_ptr<Node> temp_node = temp_root->right;
    temp_root->right = temp_node->left;
    temp_node->left = temp_root;
    temp_root = temp_node;
    return temp_root;
  }

  std::shared_ptr<Node> Splay(const std::string& key,
                              std::shared_ptr<Node> node) {
    if (node == nullptr || node->key == key) {
      return node;
    }

    // Key is somewhere in the left
    if (key.compare(node->key) < 0) {

      if (node->left == nullptr) {
        return node;
      }

      // Zig-zig
      if (key.compare(node->left->key) < 0) {
        node->left->left = Splay(key, node->left->left);
        node = RotateRight(node);
      }

      // Zig-zag
      else if (key.compare(node->left->key) > 0) {
        node->left->right = Splay(key, node->left->right);

        if (node->left->right != nullptr) {
          node->left = RotateLeft(node->left);
        }
      }

      node = node->left != nullptr ? RotateRight(node) : node;
      return node;
    }

    // Key is somewhere in the right
    if (node->right == nullptr) {
      return node;
    }

    // Zag-zig
    if (key.compare(node->right->key) < 0) {
      node->right->left = Splay(key, node->right->left);
      if (node->right->left != nullptr) {
        node->right = RotateRight(node->right);
      }
    }

    // Zag-zag
    else if (key.compare(node->right->key) > 0) {
      node->right->right = Splay(key, node->right->right);
      node = RotateLeft(node);
    }

    node = node->right != nullptr ? RotateLeft(node) : node;
    return node;
  }

  std::shared_ptr<Node> Find(const std::string& key,
                             std::shared_ptr<Node> node) {
    return Splay(key, node);
  }

  std::shared_ptr<Node> Insert(const std::string& key, const std::string& value,
                               std::shared_ptr<Node> node) {
    if (node == nullptr) {
      return std::make_shared<Node>(key, value);
    }

    node = Splay(key, node);
    if (key == node->key) {
      return node;
    }

    std::shared_ptr<Node> new_node = std::make_shared<Node>(key, value);
    if (key.compare(node->key) < 0) {
      new_node->right = node;
      new_node->left = node->left;
      node->left = nullptr;
    } else {
      new_node->left = node;
      new_node->right = node->right;
      node->right = nullptr;
    }
    return new_node;
  }

 public:
  SplayTree() : root_(nullptr) {}

  std::string Find(const std::string& key) {
    root_ = Find(key, root_);
    if (root_ != nullptr && root_->key == key) {
      return root_->value;
    }
    return "";
  }

  void Insert(const std::string& key, const std::string& value) {
    root_ = Insert(key, value, root_);
  }
};

void Solver() {
  uint32_t key_amount;
  std::cin >> key_amount;

  SplayTree name_to_car;
  SplayTree car_to_name;

  std::string name;
  std::string car;

  for (uint32_t i = 0; i < key_amount; ++i) {
    std::cin >> name >> car;
    name_to_car.Insert(name, car);
    car_to_name.Insert(car, name);
  }

  uint32_t request_amount;
  std::cin >> request_amount;
  std::string request;

  for (uint32_t i = 0; i < request_amount; ++i) {
    std::cin >> request;

    std::string result = name_to_car.Find(request);
    if (result.empty()) {
      result = car_to_name.Find(request);
    }
    std::cout << result << std::endl;
  }
}

int main() { Solver(); }
