#pragma once
#include "LongLong.h"

class Money {
private:
    LongLong hryvnia;
    unsigned char kopeck;

public:
    Money();
    Money(LongLong h, unsigned char k);
    Money(const Money& r);

    LongLong getHryvnia() const { return hryvnia; }
    unsigned char getKopeck() const { return kopeck; }
    void setHryvnia(LongLong h) { hryvnia = h; }
    void setKopeck(unsigned char k) { if (k < 100) kopeck = k; }

    Money& operator=(const Money& r);
    operator string() const;

    Money& operator++();
    Money operator++(int);
    Money& operator--();
    Money operator--(int);

    friend Money operator+(const Money& l, const Money& r);
    friend Money operator-(const Money& l, const Money& r);

    // --- 2 ОПЕРАЦІЇ ДІЛЕННЯ ---
    friend double operator/(const Money& l, const Money& r); // Аналог divSum (повертає double)
    friend Money operator/(const Money& l, double n);        // Аналог divNum (повертає Money)

    friend Money operator*(const Money& l, double n);        // Множення на число

    // --- Всі 6 операцій порівняння ---
    friend bool operator==(const Money& l, const Money& r);
    friend bool operator!=(const Money& l, const Money& r);
    friend bool operator>(const Money& l, const Money& r);
    friend bool operator<(const Money& l, const Money& r);
    friend bool operator>=(const Money& l, const Money& r);
    friend bool operator<=(const Money& l, const Money& r);

    friend ostream& operator<<(ostream& out, const Money& obj);
    friend istream& operator>>(istream& in, Money& obj);
};