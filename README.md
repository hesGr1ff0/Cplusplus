# Mathematics in C++

Numerical experiments on two classical problems in analysis and number theory: the convergence of the Basel series to $\pi^2/6$, and the search for perfect numbers. Each program is short, and the emphasis is on connecting the observed output to the theorem that explains it.

## 1. The Basel problem (`baselProblem.cpp`)

### Background

The Basel problem asks for the exact value of

$$\sum_{n=1}^{\infty} \frac{1}{n^2}.$$

Euler showed in 1734 that the sum equals $\pi^2/6 \approx 1.6449340668$. This program computes the partial sums $S_N = \sum_{n=1}^{N} 1/n^2$ and measures how quickly they approach the limit.

### Rate of convergence

Because $1/x^2$ is decreasing, comparing the tail of the series with an integral (the integral test) gives

$$\frac{1}{N+1} \;<\; \frac{\pi^2}{6} - S_N \;<\; \frac{1}{N}.$$

The error after $N$ terms is therefore approximately $1/N$, so $N \cdot \text{error} \to 1$. Convergence is slow: each additional correct decimal digit requires roughly ten times as many terms.

### Results

| $N$ | $S_N$ | Error | $N \cdot$ Error |
|---:|---:|---:|---:|
| 10 | 1.5497677312 | 9.5166e-02 | 0.951663 |
| 100 | 1.6349839002 | 9.9502e-03 | 0.995017 |
| 1,000 | 1.6439345667 | 9.9950e-04 | 0.999500 |
| 10,000 | 1.6448340718 | 9.9995e-05 | 0.999950 |
| 100,000 | 1.6449240669 | 9.9999e-06 | 0.999995 |

The final column approaches 1, exactly as the integral bounds predict.

### An implementation detail worth noting

A natural first implementation writes `1.0 / (n * n)` with `n` an `int`. For $n > 46340$, the product $n^2$ exceeds the largest 32-bit signed integer, and the overflow corrupts the result; in testing, the sum to $N = 100{,}000$ evaluated to `inf`. Converting `n` to `double` before squaring avoids the problem.

## 2. Perfect numbers (`perfectNumbers.cpp`)

### Background

A positive integer is *perfect* if it equals the sum of its proper divisors; for example, $28 = 1 + 2 + 4 + 7 + 14$. Equivalently, $\sigma(n) = 2n$, where $\sigma$ denotes the sum of all divisors.

### Method

The program reads an upper bound $M$ and tests every integer up to $M$. Divisors occur in pairs $(i, n/i)$ with $i \le \sqrt{n}$, so trial division need only run to $\sqrt{n}$, adding both members of each pair (and adding a square root only once). This gives $O(\sqrt{n})$ work per number and $O(M^{3/2})$ in total.

### Results

For $M = 100{,}000$ the program outputs:

```
6 28 496 8128
```

### Connection to the Euclid–Euler theorem

Every number above has the form $2^{p-1}(2^p - 1)$ with $2^p - 1$ prime: $p = 2, 3, 5, 7$ respectively. Euclid proved that every such number is perfect, and Euler proved the converse for even numbers, so the even perfect numbers correspond exactly to the Mersenne primes. Whether any odd perfect number exists remains an open problem.

The theorem also exposes the limits of brute force. The next perfect number, $2^{12}(2^{13} - 1) = 33{,}550{,}336$, would require on the order of $10^{11}$ operations to reach by trial division, whereas the theorem produces it immediately once one knows that $2^{13} - 1 = 8191$ is prime.

## Building and running

Both programs use only the C++ standard library and compile with any C++17 compiler.

```bash
g++ -std=c++17 -O2 -Wall -Wextra baselProblem.cpp -o basel
./basel

g++ -std=c++17 -O2 -Wall -Wextra perfectNumbers.cpp -o perfect
echo 100000 | ./perfect
```

## Possible extensions

- Accelerate the Basel series with the Euler–Maclaurin correction $\pi^2/6 \approx S_N + 1/N - 1/(2N^2)$, and measure the improvement.
- Sum the Basel series from smallest to largest term and compare the floating-point rounding error with forward summation.
- Generate perfect numbers directly from the Euclid–Euler theorem using a primality test (such as the Lucas–Lehmer test) on Mersenne numbers.

## References

- Aigner, M., and Ziegler, G. M. *Proofs from THE BOOK*. Springer. The chapter on $\zeta(2)$ gives several elegant proofs of the Basel identity.
- Hardy, G. H., and Wright, E. M. *An Introduction to the Theory of Numbers*. Oxford University Press. Chapter 16 covers perfect numbers and the Euclid–Euler theorem.
