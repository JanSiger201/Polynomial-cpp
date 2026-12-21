#include "Poly.h"

#include <cmath>
#include <stdexcept>

Poly::Poly(double constant)
{
    if (constant != 0.0) {
        coeffs[0] = constant;
    }
}

double& Poly::operator[](int deg)
{
    if (deg < 0) {
        throw std::out_of_range("Negative degree");
    }
    return coeffs[deg];
}

double Poly::operator[](int deg) const
{
    if (deg < 0) {
        throw std::out_of_range("Negative degree");
    }
    auto it = coeffs.find(deg);
    if (it != coeffs.end()) {
        return it->second;
    }
    return 0.0;
}

double Poly::operator()(double x) const
{
    double result = 0.0;
    for (const auto& term : coeffs) {
        result += term.second * std::pow(x, term.first);
    }
    return result;
}

Poly& Poly::operator+=(const Poly& rhs)
{
    for (const auto& term : rhs.coeffs) {
        coeffs[term.first] += term.second;
        if (coeffs[term.first] == 0.0) {
            coeffs.erase(term.first);
        }
    }
    return *this;
}

Poly& Poly::operator-=(const Poly& rhs)
{
    for (const auto& term : rhs.coeffs) {
        coeffs[term.first] -= term.second;
        if (coeffs[term.first] == 0.0) {
            coeffs.erase(term.first);
        }
    }
    return *this;
}

Poly& Poly::operator*=(const Poly& rhs)
{
    Poly result;
    for (const auto& lhsTerm : coeffs) {
        for (const auto& rhsTerm : rhs.coeffs) {
            int newDeg = lhsTerm.first + rhsTerm.first;
            result.coeffs[newDeg] += lhsTerm.second * rhsTerm.second;
            if (result.coeffs[newDeg] == 0.0) {
                result.coeffs.erase(newDeg);
            }
        }
    }
    coeffs = std::move(result.coeffs);
    return *this;
}

void Poly::printSign(std::ostream& os, double coeff, bool first) const
{
	if (first) {
            if (coeff < 0.0) {
                os << "-";
            }
            first = false;
        } else {
            if (coeff < 0.0) {
                os << " - ";
            } else {
                os << " + ";
            }
        }
}

void Poly::printTerm(std::ostream& os, int deg, double absCoeff) const
{
	    if (deg == 0 || absCoeff != 1.0) {
			os << absCoeff;
        }

        if (deg == 1) {
            os << "x";
        } else if (deg > 1) {
            os << "x^" << deg;
        }
}

std::ostream& operator<<(std::ostream& os, const Poly& p)
{
    bool first = true;
    for (const auto& term : p.coeffs) {
        if (term.second == 0.0) {
            continue;
        }
        p.printSign(os, term.second, first);
        p.printTerm(os, term.first, std::abs(term.second));
        first = false;

    }

    if (first) {
        os << 0;
    }

    return os;
}

Poly operator+(const Poly& lhs, const Poly& rhs)
{
    Poly result(lhs);
    result += rhs;
    return result;
}

Poly operator-(const Poly& lhs, const Poly& rhs)
{
    Poly result(lhs);
    result -= rhs;
    return result;
}

Poly operator*(const Poly& lhs, const Poly& rhs)
{
    Poly result(lhs);
    result *= rhs;
    return result;
}
