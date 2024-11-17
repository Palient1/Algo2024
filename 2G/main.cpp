#include <cstdint>
#include <iostream>
#include <vector>

void RadixSort(std::vector<int64_t>& vec) {
  const int32_t kLength = 64;

  std::vector<std::vector<int64_t>> numbers(2);
  for (int32_t exp = 0; exp < kLength - 1; ++exp) {
    numbers[0].clear();
    numbers[1].clear();

    for (int32_t i = 0; i < static_cast<int32_t>(vec.size()); ++i) {
      int64_t index = (vec[i] & (1L << exp)) >> exp;
      numbers[index].push_back(vec[i]);
    }

    int32_t ind = 0;
    for (int32_t i = 0; i < 2; ++i) {
      for (int32_t j = 0; j < static_cast<int32_t>(numbers[i].size()); ++j) {
        vec[ind] = numbers[i][j];
        ++ind;
      }
    }
  }
}

int main() {
  int32_t elements_amount;
  std::cin >> elements_amount;
  std::vector<int64_t> vec;
  int64_t temp;
  for (int32_t i = 0; i < elements_amount; ++i) {
    std::cin >> temp;
    vec.push_back(temp);
  }

  RadixSort(vec);

  for (int32_t i = 0; i < elements_amount; ++i) {
    std::cout << vec[i] << std::endl;
  }
}
