#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <limits>
#include <vector>

template <typename T>
class SparseTable {
 public:
  explicit SparseTable(const std::vector<T>& vec) {
    size_t size = vec.size();
    size_t logs_amount = static_cast<size_t>(std::log2(size) + 1);

    st_.assign(size, std::vector<std::pair<size_t, size_t>>(
        logs_amount, {std::numeric_limits<size_t>::max(), std::numeric_limits<size_t>::max()})
    );

    log_.assign(size + 1, 0);
    for (size_t i = 2; i <= size; ++i) {
      log_[i] = log_[i / 2] + 1;
    }

    // Length 1
    for (size_t i = 0; i < size; ++i) {
      st_[i][0] = {i, std::numeric_limits<size_t>::max()};
    }

    for (size_t j = 1; (1LL << j) <= size; ++j) {
      for (size_t i = 0; i + (1LL << j) <= size; ++i) {
        st_[i][j] = Merge(st_[i][j - 1],
                         st_[i + (1LL << (j - 1))][j - 1], vec);
      }
    }
  }

  T Request(size_t left, size_t right, const std::vector<T>& vec) const {
    if (right - left == 1) {
      return vec[st_[left][1].second];
    }

    size_t j_ind = log_[right - left + 1];

    std::pair<size_t, size_t> res = Merge(st_[left][j_ind],
                                          st_[right - (1LL << j_ind) + 1][j_ind], vec);
    return vec[res.second];
  }

 private:
  // Store indexes of first and second min elements
  std::vector<std::vector<std::pair<size_t, size_t>>> st_;
  std::vector<size_t> log_;

  std::pair<size_t, size_t> Merge(const std::pair<size_t, size_t>& first,
                                  const std::pair<size_t, size_t>& second,
                                  const std::vector<T>& vec) const {
    std::vector<size_t> nums = {first.first, first.second,
                                second.first, second.second};

    RemoveDuplicates(nums);

    std::sort(nums.begin(), nums.end(), [&vec](size_t ind1, size_t ind2) {
      if (ind1 == std::numeric_limits<size_t>::max()) {
        return false;
      }
      if (ind2 == std::numeric_limits<size_t>::max()) {
        return true;
      }
      return vec[ind1] < vec[ind2];
    });

    if (nums.size() > 1) {
      return {nums[0], nums[1]};
    }
    return {nums[0], std::numeric_limits<size_t>::max()};
  }

  static void RemoveDuplicates(std::vector<size_t>& vec) {
    for (size_t i = 0; i < vec.size(); ++i) {
      for (size_t j = i + 1; j < vec.size(); ++j) {
        if (vec[i] == vec[j]) {
          vec.erase(vec.begin() + static_cast<uint32_t>(j));
          --j;
        }
      }
    }
  }
};

size_t Input(std::vector<int64_t>& vec) {
  size_t size;
  size_t request_amount;
  std::cin >> size >> request_amount;

  vec.resize(size);
  for (size_t i = 0; i < size; ++i) {
    std::cin >> vec[i];
  }
  return request_amount;
}

void HandleRequests(size_t request_amount,
                    SparseTable<int64_t>& st,
                    std::vector<int64_t>& vec) {
  for (size_t i = 0; i < request_amount; ++i) {
    size_t left;
    size_t right;
    std::cin >> left >> right;
    std::cout << st.Request(left - 1, right - 1, vec) << "\n";
  }
}


int main() {
  std::vector<int64_t> vec;
  size_t request_amount = Input(vec);

  SparseTable<int64_t> st(vec);

  HandleRequests(request_amount, st, vec);

  return 0;
}
