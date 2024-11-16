#include <cstdint>
#include <iostream>
#include <vector>

bool IsEnough(const std::vector<int64_t>& vec, const uint32_t& length,
              const uint32_t& required_amount) {
  uint32_t count = 1;
  uint32_t last = vec[0];
  for (uint32_t i = 0; i < vec.size(); ++i) {
    if (vec[i] - last >= length) {
      ++count;
      last = vec[i];
    }
    if (count >= required_amount) {
      return true;
    }
  }
  return false;
}

uint64_t MaxDistance(const std::vector<int64_t>& vec,
                     const uint32_t& required_amount) {
  uint64_t left = 0;
  uint64_t right = vec[vec.size() - 1] - vec[0] + 1;
  uint64_t mid;
  while (right - left > 1) {
    mid = (right + left) / 2;
    if (IsEnough(vec, mid, required_amount)) {
      left = mid;
    } else {
      right = mid;
    }
  }
  if (IsEnough(vec, right, required_amount)) {
    return right;
  }
  return left;
}

int main() {
  uint32_t stall_amount;
  uint32_t thestrals_amount;
  std::cin >> stall_amount;
  std::cin >> thestrals_amount;

  std::vector<int64_t> vec(stall_amount);
  for (uint32_t i = 0; i < stall_amount; ++i) {
    std::cin >> vec[i];
  }

  std::cout << MaxDistance(vec, thestrals_amount);
}
