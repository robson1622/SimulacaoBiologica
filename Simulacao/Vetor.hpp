#ifndef VETOR_HPP
#define VETOR_HPP

class Vetor {

private:
    int x;
    int y;

public:
    Vetor();
    Vetor(int x, int y);
    ~Vetor();

    int getX() const;
    int getY() const;

    void setX(int x);
    void setY(int y);

    Vetor operator+(const Vetor v) const;
    Vetor operator-(const Vetor v) const;

    bool operator==(const Vetor v) const;
    bool operator!=(const Vetor v) const;
};

#endif