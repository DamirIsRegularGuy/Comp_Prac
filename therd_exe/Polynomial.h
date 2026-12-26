#ifndef POLYNOMIAL_H
#define POLYNOMIAL_H

#include <string>
#include <vector>

// Index of the highest non-zero coefficient (degree of the polynomial)
int big_coeff(const std::vector<double>& a);

class Polynomial {
    private:
        std::vector<double> coeff;

    public:
        Polynomial(const std::vector<double>& nums);

        std::vector<double> get() const;

        void set(const std::vector<double>& nums);

        bool is_num() const;

        bool is_zero() const;

        Polynomial& operator=(const Polynomial& a);

        Polynomial& operator=(const std::vector<double>& a);

        Polynomial operator+(const Polynomial& a);

        Polynomial operator*(const Polynomial& a);

        Polynomial operator%(const Polynomial& a);

        Polynomial operator/(const Polynomial& a);

        Polynomial derivative();

        Polynomial nod(const Polynomial& a);

        Polynomial squareFree();
};

// ===================== Input / output helpers =====================

// Nice text form of a polynomial: x^3 - x^2 - x + 1
std::string polyToString(const Polynomial& p);

void exitOnEof();

Polynomial readPolynomial(const std::string& name);

int readInt(const std::string& prompt, int lo, int hi);

void printMenu(const Polynomial& p1, const Polynomial& p2);

#endif // POLYNOMIAL_H
