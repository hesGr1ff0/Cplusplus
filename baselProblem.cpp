#include <iostream>
#include <cmath>
#include <iomanip>

double basel_sum(int N) {
    double sum = 0.0;
    for (int n = 1; n <= N; ++n) {
        sum += 1.0 / (n * n);
    }
    return sum;
}

int main() {
    double true_value = M_PI * M_PI / 6.0;

    int values[] = {10, 100, 1000, 10000, 100000};
    for (int N : values) {
        double approx = basel_sum(N);
        double error = std::abs(approx - true_value);

        std::cout << "N=" << std::setw(6) << N << "Sum=" << std::fixed << std::setprecision(10) << approx << "Error= " << error << std::endl;

        return 0;
    }
}