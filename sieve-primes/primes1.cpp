//Alex Chen
//primes1.cpp
#include <iostream>
#include <cmath>
#include <vector>

bool isPrime(int x) {
    if (x < 2) return false;
    for (int i = 2; i <= std::sqrt(x); i++) {
        if (x % i == 0) return false;
    }
    return true;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        std::cerr << "oops" << std::endl;
        return 1;
    }

    int N = std::stoi(argv[1]);
    std::vector<int> primes;
    int count = 0;  // Initialize count

    for (int i = 2; i <= N; i++) {
        if (isPrime(i)) {
            primes.push_back(i);  // Store prime numbers in the vector
        }
    }

    for (size_t i = 0; i < primes.size(); i++) {
        std::cout << primes[i];
        if (i < primes.size() - 1) { // Check if it's not the last prime number
            std::cout << ", ";
            if ((i + 1) % 20 == 0) { // After every 20th prime, print a newline
                std::cout << "\n";
            }
        }
    }

    // Ensure ending the output with a newline, if necessary
    std::cout << std::endl;

    return 0;
}
