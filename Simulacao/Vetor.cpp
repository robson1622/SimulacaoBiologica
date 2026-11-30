#include "Vetor.hpp"

Vetor::Vetor()
    : x(0), y(0) {
}

Vetor::Vetor(int x, int y)
    : x(x), y(y) {
}

Vetor::~Vetor() = default;

int Vetor::getX() const {
    return x;
}

int Vetor::getY() const {
    return y;
}

void Vetor::setX(int x) {
    this->x = x;
}

void Vetor::setY(int y) {
    this->y = y;
}

Vetor Vetor::operator+(const Vetor v) const {
    return Vetor(x + v.x, y + v.y);
}

Vetor Vetor::operator-(const Vetor v) const {
    return Vetor(x - v.x, y - v.y);
}

bool Vetor::operator==(const Vetor v) const {
    return x == v.x && y == v.y;
}

bool Vetor::operator!=(const Vetor v) const {
    return !(*this == v);
}