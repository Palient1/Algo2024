#include <cstdint>
#include <iostream>
#include <vector>

bool IsEnough(const std::vector<int64_t>& vec, const uint32_t kLength,
              const uint32_t kRequiredAmount) {
  uint32_t count = 1;
  uint32_t last = vec[0];
  for (const int64_t& elem : vec) {
    if (elem - last >= kLength) {
      ++count;
      last = elem;
    }
    if (count >= kRequiredAmount) {
      return true;
    }
  }
  return false;
}

uint64_t MaxDistance(const std::vector<int64_t>& vec,
                     const uint32_t kRequiredAmount) {
  uint64_t left = 0;
  uint64_t right = vec[vec.size() - 1] - vec[0] + 1;
  uint64_t mid;
  while (right - left > 1) {
    mid = (right + left) / 2;
    if (IsEnough(vec, mid, kRequiredAmount)) {
      left = mid;
    } else {
      right = mid;
    }
  }
  if (IsEnough(vec, right, kRequiredAmount)) {
    return right;
  }
  return left;
}

void Input(std::vector<int64_t>& vec) {
  uint32_t stall_amount;
  std::cin >> stall_amount;

  vec.resize(stall_amount);
  for (int64_t& elem : vec) {
    std::cin >> elem;
  }
}

int main() {
  uint32_t thestrals_amount;
  std::cin >> thestrals_amount;
  std::vector<int64_t> vec;
  Input(vec);

  std::cout << MaxDistance(vec, thestrals_amount);
}
