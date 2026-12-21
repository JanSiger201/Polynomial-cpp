#ifndef POLY_H
#define POLY_H

#include <functional>
#include <map>
#include <ostream>

class Poly {
private:
    std::map<int, double, std::greater<int>> coeffs;
    
    void printSign(std::ostream& os, double coeff, bool first) const;
    void printTerm(std::ostream& os, int deg, double absCoeff) const;

public:
    Poly(double constant = 0.0);

    double& operator[](int deg);
    double operator[](int deg) const;

    double operator()(double x) const;

    Poly& operator+=(const Poly& rhs);
    Poly& operator-=(const Poly& rhs);
    Poly& operator*=(const Poly& rhs);

    friend std::ostream& operator<<(std::ostream& os, const Poly& p);
};

Poly operator+(const Poly& lhs, const Poly& rhs);
Poly operator-(const Poly& lhs, const Poly& rhs);
Poly operator*(const Poly& lhs, const Poly& rhs);

#endif
