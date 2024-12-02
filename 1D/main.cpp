#include <cstdint>
#include <iostream>
#include <vector>

bool IsEnough(const std::vector<int64_t>& vec, const uint32_t& length,
              const uint32_t& required_amount) {
  uint32_t count = 1;
  uint32_t last = vec[0];
  for (const int64_t& elem : vec) {
    if (elem - last >= length) {
      ++count;
      last = elem;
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

std::vector<int64_t> Input(const uint32_t& thestrals_amount) {
  uint32_t stall_amount;
  std::cin >> stall_amount;

  std::vector<int64_t> vec(stall_amount);
  for (int64_t& elem : vec) {
    std::cin >> elem;
  }
  return vec;
}


int main() {
  uint32_t thestrals_amount;
  std::cin >> thestrals_amount;
  std::vector<int64_t> vec = Input(thestrals_amount);

  std::cout << MaxDistance(vec, thestrals_amount);
}
