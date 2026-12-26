#include "Polynomial.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <stdexcept>

int big_coeff(const std::vector<double>& a) {
    const double EPS = 1e-12;

    for (int i = static_cast<int>(a.size()) - 1; i > 0; i--) {
        if (std::abs(a[i]) > EPS)
            return i;
    }

    return 0;
}

Polynomial::Polynomial(const std::vector<double>& nums): coeff(nums) {}

std::vector<double> Polynomial::get() const{return this->coeff;}

void Polynomial::set(const std::vector<double>& nums){coeff = nums;}

bool Polynomial::is_num() const{
    const double EPS = 1e-12;
    for (int i = 1; i < this->coeff.size(); i++) {
        if (std::abs(this->coeff[i]) > EPS) return false;
    }

    return true;
}

bool Polynomial::is_zero() const {
    const double EPS = 1e-12;
    for (double x : coeff) {
        if (std::abs(x) > EPS) return false;
    }

    return true;
}

Polynomial& Polynomial::operator=(const Polynomial& a) {
    this->coeff = a.get();
    return *this;
}

Polynomial& Polynomial::operator=(const std::vector<double>& a){
    this->coeff = a;
    return *this;
}

Polynomial Polynomial::operator+(const Polynomial& a){
    std::vector<double> res;
    int n = this->coeff.size();
    int m = a.get().size();
    int max_len = std::max(n,m);
    res.resize(max_len, 0);
    for(int i=0; i<n; i++) res[i] += this->coeff[i];
    for(int i=0; i<m; i++) res[i] += a.get()[i];
    return Polynomial(res);
}

Polynomial Polynomial::operator*(const Polynomial& a){
    std::vector<double> res;
    int n = this->coeff.size();
    int m = a.get().size();
    res.resize(n+m-1, 0);
    for(int i=0; i<n; i++){
        for(int j=0; j<m; j++){
            res[i+j] += this->coeff[i]*a.get()[j];
        }
    }
    return Polynomial(res);
}

Polynomial Polynomial::operator%(const Polynomial& a){

    if(a.is_zero()) throw std::invalid_argument("деление на нулевой полином");

    if(a.is_num()) return Polynomial({0});

    int divisor_degree = big_coeff(a.get());

    if(big_coeff(this->coeff) < divisor_degree) return *this;

    Polynomial minus_1({-1});

    //остаток
    std::vector<double> remainder = this->coeff;
    //полином остатка
    Polynomial current(remainder);

    while(big_coeff(remainder) >= divisor_degree){

        int remainder_degree = big_coeff(remainder);
        int shift = remainder_degree - divisor_degree;

        double num = remainder[remainder_degree]/a.get()[divisor_degree];

        std::vector<double> term(shift + 1, 0);
        term[shift] = num;
        Polynomial monomial(term);

        current = remainder;
        current = current + (minus_1*monomial*a);
        remainder = current.get();
    }

    // Убираем старшие нулевые коэффициенты
    const double EPS = 1e-12;
    while (remainder.size() > 1 && std::abs(remainder.back()) < EPS)
        remainder.pop_back();

    return Polynomial(remainder);

}

Polynomial Polynomial::operator/(const Polynomial& a){

    if(a.is_zero()) throw std::invalid_argument("деление на нулевой полином");

    int divisor_degree = big_coeff(a.get());
    int this_degree = big_coeff(this->coeff);

    if(this_degree < divisor_degree) return Polynomial({0});

    Polynomial minus_1({-1});

    //остаток
    std::vector<double> remainder = this->coeff;
    //частное
    std::vector<double> res(this_degree - divisor_degree + 1, 0);
    //полином остатка
    Polynomial current(remainder);

    while(!current.is_zero() && big_coeff(remainder) >= divisor_degree){

        int remainder_degree = big_coeff(remainder);
        int shift = remainder_degree - divisor_degree;

        double num = remainder[remainder_degree]/a.get()[divisor_degree];

        std::vector<double> term(shift + 1, 0);
        term[shift] = num;
        Polynomial monomial(term);

        res[shift] = num;

        current = remainder;
        current = current + (minus_1*monomial*a);
        remainder = current.get();
    }

    return Polynomial(res);

}

Polynomial Polynomial::derivative(){
    if(this->coeff.size() <= 1) return Polynomial({0});

    std::vector<double> res(coeff.size()-1);

    for(int i=1; i<this->coeff.size(); i++) res[i-1] = i*this->coeff[i];

    return Polynomial(res);
}

Polynomial Polynomial::nod(const Polynomial& a){
    Polynomial p = *this;
    Polynomial q = a;

    while(!q.is_zero()){
        Polynomial r = p % q;
        p = q;
        q = r;
    }

    if(!p.is_zero()){
        double lead = p.coeff[big_coeff(p.coeff)];
        for (auto& c : p.coeff) c /= lead;
    }
    return p;
}

Polynomial Polynomial::squareFree(){
    Polynomial f = *this;
    if(f.is_zero()) return f;
    return f / f.nod(f.derivative());

}


// ===================== Input / output for main =====================

// Красивая запись полинома: x^3 - x^2 - x + 1
// Nice text form of a polynomial: x^3 - x^2 - x + 1
std::string polyToString(const Polynomial& p) {
    const double EPS = 1e-12;
    if (p.is_zero()) return "0";

    std::vector<double> c = p.get();
    std::ostringstream out;
    bool first = true;

    for (int i = big_coeff(c); i >= 0; i--) {
        if (std::abs(c[i]) <= EPS) continue;
        double a = std::abs(c[i]);

        if (first) {
            if (c[i] < 0) out << "-";
        } else {
            out << (c[i] < 0 ? " - " : " + ");
        }
        first = false;

        if (std::abs(a - 1.0) > EPS || i == 0) out << a;
        if (i >= 1) out << "x";
        if (i > 1) out << "^" << i;
    }
    return out.str();
}

void exitOnEof() {
    std::cout << "\nInput ended.\n";
    std::exit(0);
}

Polynomial readPolynomial(const std::string& name) {
    while (true) {
        std::cout << "Enter the coefficients of " << name
                  << " separated by spaces, from the highest power to the lowest.\n"
                  << "Example: for x^3 - x^2 - x + 1 type: 1 -1 -1 1\n> ";
        std::string line;
        if (!std::getline(std::cin, line)) exitOnEof();

        std::istringstream iss(line);
        std::vector<double> nums;
        double x;
        while (iss >> x) nums.push_back(x);

        if (!iss.eof() || nums.empty()) {
            std::cout << "Error: please type only numbers separated by spaces. Try again.\n\n";
            continue;
        }
        std::reverse(nums.begin(), nums.end()); // inside we store from the lowest power to the highest
        return Polynomial(nums);
    }
}

int readInt(const std::string& prompt, int lo, int hi) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) exitOnEof();

        std::istringstream iss(line);
        int v;
        if ((iss >> v) && (iss >> std::ws).eof() && v >= lo && v <= hi) return v;
        std::cout << "Error: please type a whole number from " << lo << " to " << hi << ".\n";
    }
}

void printMenu(const Polynomial& p1, const Polynomial& p2) {
    std::cout << "\n==================== MENU ====================\n"
              << "P1 = " << polyToString(p1) << "\n"
              << "P2 = " << polyToString(p2) << "\n"
              << "----------------------------------------------\n"
              << "1. Add                 P1 + P2\n"
              << "2. Multiply            P1 * P2\n"
              << "3. Divide (quotient)   P1 / P2\n"
              << "4. Remainder           P1 % P2\n"
              << "5. Derivatives         P1' and P2'\n"
              << "6. GCD                 GCD(P1, P2)\n"
              << "7. Square-free part    of P1 and P2\n"
              << "8. Enter new polynomials\n"
              << "0. Exit\n"
              << "==============================================\n";
}
