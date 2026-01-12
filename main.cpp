#include <gmpxx.h>
#include <iostream>
#include <chrono>

std::pair<mpz_class, mpz_class> fib_pair(int);
mpz_class fib(int);

int main() {
    int n = 25000;
    
    for (int i = 0; i < 10; ++i) {
        auto start = std::chrono::high_resolution_clock::now();
        mpz_class res = fib(n);
        auto end = std::chrono::high_resolution_clock::now();

        std::chrono::duration<double, std::milli> elapsed = end - start;
        std::cout << "Computation time: " << elapsed.count() << "ms" << std::endl;
    }
    
    // std::cout << res << "\n";

    return 0;
}

std::pair<mpz_class, mpz_class> fib_pair(int n) {
    if (n == 0) {
        return {0, 1};
    }

    auto [a, b] = fib_pair(n / 2);

    mpz_class c = a * (2*b - a);
    mpz_class d = a*a + b*b;

    if (n % 2 == 0) {
        return {c, d};
    } else {
        return {d, c+d};
    }
}

mpz_class fib(int n) {
    return fib_pair(n).first;
}

// F(2n+1) = F(n+1)^2 + F(n)^2
// F(2n) = F(n)[2F(n+1) - F(n)]
// F(2n-1) = F(n)^2 + F(n-1)^2