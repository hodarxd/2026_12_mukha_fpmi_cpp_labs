#pragma once

#include <iostream>
#include <cmath>
#include <cstdlib>

class Complex {
private:
    double re_;
    double im_;

public:
    Complex(double re = 0, double im = 0);
    Complex(const Complex& other);

    Complex& operator=(const Complex& other);

    bool operator==(const Complex& other) const;
    bool operator!=(const Complex& other) const;

    Complex operator+() const;
    Complex operator-() const;

    Complex operator+(const Complex& other) const;
    Complex operator-(const Complex& other) const;
    Complex operator*(const Complex& other) const;
    Complex operator/(const Complex& other) const;

    Complex operator+(double other) const;
    Complex operator-(double other) const;
    Complex operator*(double other) const;
    Complex operator/(double other) const;

    Complex& operator+=(const Complex& other);
    Complex& operator+=(double other);
    Complex& operator-=(const Complex& other);
    Complex& operator-=(double other);
    Complex& operator*=(const Complex& other);
    Complex& operator*=(double other);
    Complex& operator/=(const Complex& other);
    Complex& operator/=(double other);

    double Real() const;
    void Real(double re);
    double Imag() const;
    void Imag(double im);
    double Abs() const;

    friend std::ostream& operator<<(std::ostream& out, const Complex& c);
    friend std::istream& operator>>(std::istream& in, Complex& c);
};