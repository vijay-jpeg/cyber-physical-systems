#include <iostream>
#include "PrimeChecker.hpp"
// add comment here. I dont't have time
int main(int argc, char** argv) {
    if (argc == 2) {
        int number = std::stoi(argv[1]);
        PrimeChecker pc;
        std::cout << "Elmaryul, Abdelmoez; " << number << " is a prime number? " << pc.isPrime(number) << std::endl;
    }
    return 0;
}
