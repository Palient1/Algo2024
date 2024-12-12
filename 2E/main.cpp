#include <cstdint>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <vector>

template <typename T>
T FindPivot(const std::vector<T>& vec, const uint64_t kLeft,
            const uint64_t kRight) {
  if (kLeft >= kRight) {
    return vec[kRight];
  }
  uint64_t pivot_ind = kLeft + std::rand() % (kRight - kLeft);
  return vec[pivot_ind];
}

template <typename T, typename Comparator = std::less<T>>
uint64_t Partition(std::vector<T>& vec, const uint64_t kLeft,
                   const uint64_t kRight, const T& pivot) {
  Comparator comparator;
  uint64_t index = kLeft;
  for (uint64_t i = kLeft; i < kRight; ++i) {
    if (comparator(vec[i], pivot)) {
      std::swap(vec[index], vec[i]);
      index++;
    }
  }
  std::swap(vec[index], vec[kRight]);
  return index;
}

template <typename T, typename Comparator = std::less<T>>
void QuickSort(std::vector<T>& vec, const uint64_t kLeft,
               const uint64_t kRight) {
  if (kLeft >= kRight) {
    return;
  }

  T pivot = FindPivot<T>(vec, kLeft, kRight);
  uint64_t middle = Partition<T, Comparator>(vec, kLeft, kRight, pivot);
  QuickSort<T, Comparator>(vec, kLeft, middle - 1);
  QuickSort<T, Comparator>(vec, middle + 1, kRight);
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
