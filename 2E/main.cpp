#include <iostream>
#include <vector>

int64_t Partition(std::vector<int64_t>& vec, const int64_t& left,
                  const int64_t& right) {
  int64_t pivot = vec[right];
  int64_t index = left;
  for (int64_t i = left; i < right; ++i) {
    if (vec[i] < pivot) {
      std::swap(vec[index], vec[i]);
      index++;
    }
  }
  std::swap(vec[index], vec[right]);
  return index;
}

void QuickSort(std::vector<int64_t>& vec, const int64_t& left,
               const int64_t& right) {
  if (left >= right) {
    return;
  }

  int64_t pivot = Partition(vec, left, right);
  QuickSort(vec, left, pivot - 1);
  QuickSort(vec, pivot + 1, right);
}

int main() {
  int64_t elements_amount;
  std::cin >> elements_amount;
  int64_t temp;

  std::vector<int64_t> vec;
  for (int i = 0; i < elements_amount; ++i) {
    std::cin >> temp;
    vec.push_back(temp);
  }

  QuickSort(vec, 0, elements_amount - 1);
  for (int i = 0; i < elements_amount; ++i) {
    std::cout << vec[i] << ' ';
  }
}
