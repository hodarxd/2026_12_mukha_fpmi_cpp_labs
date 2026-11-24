#include "oop_complex.h"

Complex::Complex(double re, double im) : re_(re), im_(im) {
}

Complex::Complex(const Complex& other) {
    re_ = other.re_;
    im_ = other.im_;
}

Complex& Complex::operator=(const Complex& other) {
    if (this == &other)
        return *this;
    re_ = other.re_;
    im_ = other.im_;
    return *this;
}

bool Complex::operator==(const Complex& other) const {
    return (re_ == other.re_ && im_ == other.im_);
}

bool Complex::operator!=(const Complex& other) const {
    return !(*this == other);
}

Complex Complex::operator+() const {
    return *this;
}

Complex Complex::operator-() const {
    return Complex(-re_, -im_);
}

Complex Complex::operator+(const Complex& other) const {
    return Complex(re_ + other.re_, im_ + other.im_);
}

Complex Complex::operator-(const Complex& other) const {
    return Complex(re_ - other.re_, im_ - other.im_);
}

Complex Complex::operator+(double other) const {
    return Complex(re_ + other, im_);
}

Complex Complex::operator-(double other) const {
    return Complex(re_ - other, im_);
}

Complex Complex::operator*(const Complex& other) const {
    return Complex(re_ * other.re_ - im_ * other.im_, re_ * other.im_ + other.re_ * im_);
}

Complex Complex::operator/(const Complex& other) const {
    double den = other.re_ * other.re_ + other.im_ * other.im_;
    if (den == 0) {
        std::cerr << "Division by zero!";
        std::exit(1);
    }
    double new_re = (re_ * other.re_ + im_ * other.im_) / den;
    double new_im = (im_ * other.re_ - re_ * other.im_) / den;
    return Complex(new_re, new_im);
}

Complex Complex::operator*(double other) const {
    return Complex(re_ * other, im_ * other);
}

Complex Complex::operator/(double other) const {
    if (other == 0) {
        std::cerr << "Division by zero!";
        std::exit(1);
    }
    return Complex(re_ / other, im_ / other);
}

Complex& Complex::operator+=(const Complex& other) {
    *this = *this + other;
    return *this;
}

Complex& Complex::operator+=(double other) {
    *this = *this + other;
    return *this;
}

Complex& Complex::operator-=(const Complex& other) {
    *this = *this - other;
    return *this;
}

Complex& Complex::operator-=(double other) {
    *this = *this - other;
    return *this;
}

Complex& Complex::operator*=(const Complex& other) {
    *this = *this * other;
    return *this;
}

Complex& Complex::operator*=(double other) {
    *this = *this * other;
    return *this;
}

Complex& Complex::operator/=(const Complex& other) {
    double den = other.re_ * other.re_ + other.im_ * other.im_;
    if (den == 0) {
        std::cerr << "Division by zero!";
        std::exit(1);
    }
    *this = *this / other;
    return *this;
}

Complex& Complex::operator/=(double other) {
    if (other == 0) {
        std::cerr << "Division by zero!";
        std::exit(1);
    }
    *this = *this / other;
    return *this;
}

double Complex::Real() const {
    return re_;
}
void Complex::Real(double re) {
    re_ = re;
}
double Complex::Imag() const {
    return im_;
}
void Complex::Imag(double im) {
    im_ = im;
}
double Complex::Abs() const {
    return std::sqrt(re_ * re_ + im_ * im_);
}

std::ostream& operator<<(std::ostream& out, const Complex& c) {
    out << c.re_ << " + " << c.im_ << "i";
    return out;
}

std::istream& operator>>(std::istream& in, Complex& c) {
    in >> c.re_ >> c.im_;
    return in;
}