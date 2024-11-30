#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <vector>

class AverageNoise {
 private:
  std::vector<double> logs_;
  std::vector<double> prefixSum_;

  static std::vector<double> Log(const std::vector<double>& vec) {
    std::vector<double> res(vec.size());
    for (size_t i = 0; i < res.size(); ++i) {
      res[i] = log(vec[i]);
    }
    return res;
  }

  static std::vector<double> PrefixSum(const std::vector<double>& vec) {
    std::vector<double> res(vec.size() + 1);
    res[0] = 0;
    for (size_t i = 1; i < res.size(); ++i) {
      res[i] = res[i - 1] + vec[i - 1];
    }
    return res;
  }

 public:
  explicit AverageNoise(const std::vector<double>& vec)
      : logs_(Log(vec)), prefixSum_(PrefixSum(logs_)) {}

  double HandleRequest(const uint32_t& left, const uint32_t& right) {
    double result = prefixSum_[right + 1] - prefixSum_[left];
    result /= static_cast<double>(right - left + 1);
    result = exp(result);
    return result;
  }
};

std::vector<double> Input(const int8_t& kPrecision) {
  size_t num_amount;
  std::cin >> num_amount;
  std::cout << std::fixed << std::setprecision(kPrecision);

  std::vector<double> vec(num_amount);
  for (uint32_t i = 0; i < num_amount; ++i) {
    std::cin >> vec[i];
  }

  return vec;
}

void Solver(std::vector<double>& vec) {
  AverageNoise average_noise(vec);

  size_t request_amount;
  std::cin >> request_amount;

  uint32_t left;
  uint32_t right;
  for (uint32_t i = 0; i < request_amount; ++i) {
    std::cin >> left;
    std::cin >> right;

    std::cout << average_noise.HandleRequest(left, right) << '\n';
  }
}

int main() {
  const int8_t kPrecision = 6;

  std::vector<double> vec = Input(kPrecision);

  Solver(vec);
}
