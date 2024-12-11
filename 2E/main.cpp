#include <cstdint>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <vector>

template <typename T>
T FindPivot(const std::vector<T>& vec, const uint64_t& left,
            const uint64_t& right) {
  if (left >= right) {
    return vec[right];
  }
  uint64_t pivot_ind = left + std::rand() % (right - left);
  return vec[pivot_ind];
}

template <typename T, typename Comparator = std::less<T>>
uint64_t Partition(std::vector<T>& vec, const uint64_t& left,
                   const uint64_t& right, const T& pivot) {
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

template <typename T, typename Comparator = std::less<T>>
void QuickSort(std::vector<T>& vec, const uint64_t& left,
               const uint64_t& right) {
  if (left >= right) {
    return;
  }

  T pivot = FindPivot<T>(vec, left, right);
  uint64_t middle = Partition<T, Comparator>(vec, left, right, pivot);
  QuickSort<T, Comparator>(vec, left, middle - 1);
  QuickSort<T, Comparator>(vec, middle + 1, right);
}

template <typename T>
size_t Input(std::vector<T>& vec) {
  size_t elements_amount;
  std::cin >> elements_amount;
  vec.resize(elements_amount);
  for (T& elem : vec) {
    std::cin >> elem;
  }
  return elements_amount;
}

void Output(const std::vector<int64_t>& vec) {
  for (const int64_t& elem : vec) {
    std::cout << elem << ' ';
  }
}

int main() {
  std::vector<int64_t> vec;
  size_t elements_amount = Input<int64_t>(vec);

  QuickSort<int64_t>(vec, 0, elements_amount - 1);

  Output(vec);
}
