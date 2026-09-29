// Numerical study of the Basel problem: the partial sums of 1/n^2
// converge to pi^2/6, with an error of approximately 1/N after N terms.

#include <cmath>
#include <iomanip>
#include <iostream>

double basel_sum(int N) {
    double sum = 0.0;
    for (int n = 1; n <= N; ++n) {
        // Convert to double before squaring: n * n in int arithmetic
        // overflows once n exceeds 46340.
        sum += 1.0 / (static_cast<double>(n) * n);
    }
    return sum;
}

int main() {
    const double pi = std::acos(-1.0);
    const double true_value = pi * pi / 6.0;
    const int values[] = {10, 100, 1000, 10000, 100000};

    std::cout << std::setw(8) << "N"
              << std::setw(16) << "S_N"
              << std::setw(14) << "error"
              << std::setw(12) << "N * error" << '\n';

    for (int N : values) {
        const double approx = basel_sum(N);
        const double error = std::abs(approx - true_value);

        std::cout << std::setw(8) << N
                  << std::fixed << std::setprecision(10) << std::setw(16) << approx
                  << std::scientific << std::setprecision(4) << std::setw(14) << error
                  << std::fixed << std::setprecision(6) << std::setw(12) << N * error
                  << '\n';
    }
    return 0;  // outside the loop, so that every N is processed
}
