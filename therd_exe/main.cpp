#include <iostream>

#include "Polynomial.h"

int main(){
    std::cout << "=== Polynomial calculator ===\n\n";
    Polynomial p1 = readPolynomial("P1");
    Polynomial p2 = readPolynomial("P2");

    while (true) {
        printMenu(p1, p2);
        int choice = readInt("Your choice: ", 0, 8);

        if (choice == 0) break;

        if (choice == 8) {
            std::cout << "\n";
            p1 = readPolynomial("P1");
            p2 = readPolynomial("P2");
            continue;
        }

        std::cout << "\n";
        try {
            switch (choice) {
                case 1:
                    std::cout << "P1 + P2 = " << polyToString(p1 + p2) << "\n";
                    break;
                case 2:
                    std::cout << "P1 * P2 = " << polyToString(p1 * p2) << "\n";
                    break;
                case 3: {
                    std::string res = polyToString(p1 / p2); // first calculate, then print
                    std::cout << "P1 / P2 = " << res << "\n";
                    break;
                }
                case 4: {
                    std::string res = polyToString(p1 % p2);
                    std::cout << "P1 % P2 = " << res << "\n";
                    break;
                }
                case 5:
                    std::cout << "P1' = " << polyToString(p1.derivative()) << "\n";
                    std::cout << "P2' = " << polyToString(p2.derivative()) << "\n";
                    break;
                case 6:
                    std::cout << "GCD(P1, P2) = " << polyToString(p1.nod(p2)) << "\n";
                    break;
                case 7:
                    std::cout << "Square-free part of P1 = " << polyToString(p1.squareFree()) << "\n";
                    std::cout << "Square-free part of P2 = " << polyToString(p2.squareFree()) << "\n";
                    break;
            }
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }

        std::cout << "\n1 - back to the menu\n0 - exit\n";
        if (readInt("Your choice: ", 0, 1) == 0) break;
    }

    std::cout << "Goodbye!\n";
    return 0;
}
