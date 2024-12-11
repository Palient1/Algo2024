#include <cstdint>
#include <iostream>
#include <vector>

void RadixSort(std::vector<int64_t>& vec) {
  const uint32_t kLength = 64;

  std::vector<std::vector<int64_t>> numbers(2);
  for (uint32_t exp = 0; exp < kLength - 1; ++exp) {
    numbers[0].clear();
    numbers[1].clear();

    for (int32_t i = 0; i < static_cast<int32_t>(vec.size()); ++i) {
      int64_t index = (vec[i] & (1L << exp)) >> exp;
      numbers[index].push_back(vec[i]);
    }

    uint32_t ind = 0;
    for (uint32_t i = 0; i < 2; ++i) {
      for (uint32_t j = 0; j < numbers[i].size(); ++j) {
        vec[ind] = numbers[i][j];
        ++ind;
      }
    }
  }
}

void Input(std::vector<int64_t>& vec) {
  size_t elements_amount;
  std::cin >> elements_amount;
  vec.resize(elements_amount);
  for (int64_t elem : vec) {
    std::cin >> elem;
  }
}

void Output(const std::vector<int64_t>& vec) {
  for (int64_t element : vec) {
    std::cout << element << std::endl;
  }
}

int main() {
  std::vector<int64_t> vec;

  Input(vec&);

  RadixSort(vec);

  Output(vec);
}
