#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <vector>

class AverageNoise {
 private:
  std::vector<double> logs_;
  std::vector<double> prefixSum_;

  static void Log(const std::vector<double>& vec, std::vector<double>& logs) {
    for (size_t i = 0; i < logs.size(); ++i) {
      logs[i] = log(vec[i]);
    }
  }

  static void PrefixSum(const std::vector<double>& vec,
                        std::vector<double>& prefix_sum) {
    prefix_sum[0] = 0;
    for (size_t i = 1; i < prefix_sum.size(); ++i) {
      prefix_sum[i] = prefix_sum[i - 1] + vec[i - 1];
    }
  }

 public:
  AverageNoise(const std::vector<double>& vec, std::vector<double>& logs,
               std::vector<double>& prefix_sum)
      : logs_(logs), prefixSum_(prefix_sum) {
    Log(vec, logs_);
    PrefixSum(vec, prefixSum_);
  }

  [[nodiscard]] double HandleRequest(const uint32_t kLeft,
                                     const uint32_t kRight) const {
    double result = prefixSum_[kRight + 1] - prefixSum_[kLeft];
    result /= static_cast<double>(kRight - kLeft + 1);
    result = exp(result);
    return result;
  }
};

void Input(const int8_t kPrecision, std::vector<double>& vec) {
  size_t num_amount;
  std::cin >> num_amount;
  std::cout << std::fixed << std::setprecision(kPrecision);

  vec.resize(num_amount);

  for (double& elem : vec) {
    std::cin >> elem;
  }
}

void Solver(std::vector<double>& vec) {
  std::vector<double> logs(vec.size());
  std::vector<double> prefix_sum(vec.size() + 1);

  AverageNoise average_noise(vec, logs, prefix_sum);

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

  std::vector<double> vec;
  Input(kPrecision, vec);

  Solver(vec);
}
