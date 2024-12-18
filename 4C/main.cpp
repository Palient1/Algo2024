#include <cstdint>
#include <iostream>
#include <vector>

struct Pos {
 public:
  size_t x_coord;
  size_t y_coord;
  size_t z_coord;

  Pos(size_t x_coord, size_t y_coord, size_t z_coord)
             : x_coord(x_coord), y_coord(y_coord), z_coord(z_coord) {};
};

template <typename T>
class FenwickTree {
 public:
  FenwickTree() = default;

  // Size +1 to make indexation from 1
  void Resize(size_t size) {
    vec_ = std::vector<std::vector<std::vector<T>>>(size + 1,
             std::vector<std::vector<T>>(size + 1,
             std::vector<T>(size + 1, 0)));
    size_ = size;
  }

  void Update(size_t x_coord, size_t y_coord, size_t z_coord, const T& delta) {
    for (size_t xi = x_coord; xi <= size_; xi += xi & -xi) {
      for (size_t yi = y_coord; yi <= size_; yi += yi & -yi) {
        for (size_t zi = z_coord; zi <= size_; zi += zi & -zi) {
          vec_[xi][yi][zi] += delta;
        }
      }
    }
  }

  T Sum(const Pos& pos1, const Pos& pos2) {
    return SumFromFirst(pos2.x_coord, pos2.y_coord, pos2.z_coord)
           - SumFromFirst(pos1.x_coord - 1, pos2.y_coord, pos2.z_coord)
           - SumFromFirst(pos2.x_coord, pos1.y_coord - 1, pos2.z_coord)
           - SumFromFirst(pos2.x_coord, pos2.y_coord, pos1.z_coord - 1)
           + SumFromFirst(pos1.x_coord - 1, pos1.y_coord - 1, pos2.z_coord)
           + SumFromFirst(pos1.x_coord - 1, pos2.y_coord, pos1.z_coord - 1)
           + SumFromFirst(pos2.x_coord, pos1.y_coord - 1, pos1.z_coord - 1)
           - SumFromFirst(pos1.x_coord - 1, pos1.y_coord - 1, pos1.z_coord - 1);
  }

 private:
  size_t size_ = 0;
  std::vector<std::vector<std::vector<T>>> vec_;

  T SumFromFirst(size_t x_coord, size_t y_coord, size_t z_coord) {
    T result = 0;
    for (size_t xi = x_coord; xi > 0; xi -= xi & -xi) {
      for (size_t yi = y_coord; yi > 0; yi -= yi & -yi) {
        for (size_t zi = z_coord; zi > 0; zi -= zi & -zi) {
          result += vec_[xi][yi][zi];
        }
      }
    }
    return result;
  }
};

void Input(FenwickTree<int64_t>& tree) {
  size_t size;
  std::cin >> size;
  tree.Resize(size);
}

void Handler(FenwickTree<int64_t>& tree) {
  while (true) {
    size_t req;
    std::cin >> req;

    if (req == 1) {
      size_t x_coord;
      size_t y_coord;
      size_t z_coord;
      int64_t delta;
      std::cin >> x_coord >> y_coord >> z_coord >> delta;
      tree.Update(x_coord + 1, y_coord + 1, z_coord + 1, delta);
    } else if (req == 2) {
      size_t x1;
      size_t y1;
      size_t z1;
      size_t x2;
      size_t y2;
      size_t z2;
      std::cin >> x1 >> y1 >> z1 >> x2 >> y2 >> z2;
      Pos pos1(x1 + 1, y1 + 1, z1 + 1);
      Pos pos2(x2 + 1, y2 + 1, z2 + 1);
      std::cout << tree.Sum(pos1, pos2) << "\n";
    } else if (req == 3) {
      break;
    }
  }
}

int main() {
  FenwickTree<int64_t> tree;
  Input(tree);

  Handler(tree);

  return 0;
}
