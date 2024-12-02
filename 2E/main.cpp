#include <iostream>
#include <vector>
#include <cstdint>

int64_t FindPivot(const std::vector<int64_t>& vec, const uint64_t& left,
                  const uint64_t& right) {
  return vec[right];
}

template <typename T, typename Comparator = std::less<T>>
uint64_t Partition(std::vector<T>& vec, const uint64_t& left,
                  const uint64_t& right, const int64_t& pivot) {
  Comparator comparator;
  uint64_t index = left;
  for (uint64_t i = left; i < right; ++i) {
    if (comparator(vec[i], pivot)) {
      std::swap(vec[index], vec[i]);
      index++;
    }
  }
  std::swap(vec[index], vec[right]);
  return index;
}

void QuickSort(std::vector<int64_t>& vec, const uint64_t& left,
               const uint64_t& right) {
  if (left >= right) {
    return;
  }

  int64_t pivot = FindPivot(vec, left, right);
  uint64_t middle = Partition(vec, left, right, pivot);
  QuickSort(vec, left, middle - 1);
  QuickSort(vec, middle + 1, right);
}

std::vector<int64_t> Input(const size_t& elements_amount) {
  std::vector<int64_t> vec(elements_amount);
  for (int64_t& elem: vec) {
    std::cin >> elem;
  }
  return vec;
}

void Output(const uint64_t& elements_amount, const std::vector<int64_t>& vec) {
  for (int i = 0; i < elements_amount; ++i) {
    std::cout << vec[i] << ' ';
  }
}

int main() {
  size_t elements_amount;
  std::cin >> elements_amount;
  std::vector<int64_t> vec = Input(elements_amount);

  QuickSort(vec, 0, elements_amount - 1);

  Output(elements_amount, vec);
}
