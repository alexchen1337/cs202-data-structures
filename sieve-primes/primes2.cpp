//Alex Chen
//primes2.cpp
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

bool isPrime(int x) {
    if (x < 2) return false;
    for (int i = 2; i <= sqrt(x); i++) {
        if (x % i == 0) return false;
    }
    return true;
}

void expandCache(std::vector<int> &cache, int number) {
    int start = cache.back() + 1; // Start from the next number after the last prime in the cache
    for (int i = start; i <= number; i++) {
        if (isPrime(i)) cache.push_back(i); // Add prime to cache
    }
}

int main(int argc, char *argv[])
{
  int n;
  std::vector<int> cache; //store primes
  
  while(std::cin >> n){ //read numbers from input
    if (cache.empty()) cache.push_back(2); // Init. the cache with 2 (smallest prime)
     int max = *std::max_element(cache.begin(), cache.end()); // find max prime in cache

  if (n < max){
    // if find stops before end, n is in cache, so a prime is found
    if (std::find(cache.begin(), cache.end(), n) != cache.end()) std::cout << "prime" << std::endl;
    else std::cout << "not prime" << std::endl;
  }
  else {
    expandCache(cache, n); // Expand cache with new numbers
    // search through cache
      if (find(cache.begin(), cache.end(), n) != cache.end()) std::cout << "prime" << std::endl; // if found, print prime
      else std::cout << "not prime" << std::endl;
    }
  }
  return 0;
}