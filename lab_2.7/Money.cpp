#include "Money.h"
#include <sstream>

Money::Money() : hryvnia(LongLong()), kopeck(0) {}
Money::Money(LongLong h, unsigned char k) : hryvnia(h), kopeck(k < 100 ? k : 0) {}
Money::Money(const Money& r) : hryvnia(r.hryvnia), kopeck(r.kopeck) {}

Money& Money::operator=(const Money& r) {
    if (this != &r) {
        hryvnia = r.hryvnia;
        kopeck = r.kopeck;
    }
    return *this;
}

Money::operator string() const {
    stringstream sout;
    long long h_val = ((long long)hryvnia.getHigh() << 32) | hryvnia.getLow();
    sout << h_val << "," << (kopeck < 10 ? "0" : "") << (int)kopeck;
    return sout.str();
}

Money& Money::operator++() {
    long long h1 = ((long long)hryvnia.getHigh() << 32) | hryvnia.getLow();
    long long totalKopecks = h1 * 100 + kopeck;
    totalKopecks++;

    LongLong resH((long)((totalKopecks / 100) >> 32), (unsigned long)((totalKopecks / 100) & 0xFFFFFFFF));
    hryvnia = resH;
    kopeck = (unsigned char)(totalKopecks % 100);
    return *this;
}

Money Money::operator++(int) {
    Money temp(*this);
    long long h1 = ((long long)hryvnia.getHigh() << 32) | hryvnia.getLow();
    long long totalKopecks = h1 * 100 + kopeck;
    totalKopecks++;

    LongLong resH((long)((totalKopecks / 100) >> 32), (unsigned long)((totalKopecks / 100) & 0xFFFFFFFF));
    hryvnia = resH;
    kopeck = (unsigned char)(totalKopecks % 100);
    return temp;
}

Money& Money::operator--() {
    long long h1 = ((long long)hryvnia.getHigh() << 32) | hryvnia.getLow();
    long long totalKopecks = h1 * 100 + kopeck;
    totalKopecks--;
    if (totalKopecks < 0) totalKopecks = 0;

    LongLong resH((long)((totalKopecks / 100) >> 32), (unsigned long)((totalKopecks / 100) & 0xFFFFFFFF));
    hryvnia = resH;
    kopeck = (unsigned char)(totalKopecks % 100);
    return *this;
}

Money Money::operator--(int) {
    Money temp(*this);
    long long h1 = ((long long)hryvnia.getHigh() << 32) | hryvnia.getLow();
    long long totalKopecks = h1 * 100 + kopeck;
    totalKopecks--;
    if (totalKopecks < 0) totalKopecks = 0;

    LongLong resH((long)((totalKopecks / 100) >> 32), (unsigned long)((totalKopecks / 100) & 0xFFFFFFFF));
    hryvnia = resH;
    kopeck = (unsigned char)(totalKopecks % 100);
    return temp;
}

Money operator+(const Money& l, const Money& r) {
    long long h1 = ((long long)l.hryvnia.getHigh() << 32) | l.hryvnia.getLow();
    long long h2 = ((long long)r.hryvnia.getHigh() << 32) | r.hryvnia.getLow();
    long long totalKopecks1 = h1 * 100 + l.kopeck;
    long long totalKopecks2 = h2 * 100 + r.kopeck;

    long long resKopecks = totalKopecks1 + totalKopecks2;

    LongLong resH((long)((resKopecks / 100) >> 32), (unsigned long)((resKopecks / 100) & 0xFFFFFFFF));
    return Money(resH, (unsigned char)(resKopecks % 100));
}

Money operator-(const Money& l, const Money& r) {
    long long h1 = ((long long)l.hryvnia.getHigh() << 32) | l.hryvnia.getLow();
    long long h2 = ((long long)r.hryvnia.getHigh() << 32) | r.hryvnia.getLow();
    long long totalKopecks1 = h1 * 100 + l.kopeck;
    long long totalKopecks2 = h2 * 100 + r.kopeck;

    long long resKopecks = totalKopecks1 - totalKopecks2;
    if (resKopecks < 0) resKopecks = 0;

    LongLong resH((long)((resKopecks / 100) >> 32), (unsigned long)((resKopecks / 100) & 0xFFFFFFFF));
    return Money(resH, (unsigned char)(resKopecks % 100));
}

// ƒ≤À≈ÕÕﬂ 1: —ÛÏ‡ Ì‡ —ÛÏÛ (ÔÓ‚ÂÚ‡∫ ÍÓÂÙ≥ˆ≥∫ÌÚ double)
double operator/(const Money& l, const Money& r) {
    long long h1 = ((long long)l.hryvnia.getHigh() << 32) | l.hryvnia.getLow();
    long long h2 = ((long long)r.hryvnia.getHigh() << 32) | r.hryvnia.getLow();
    long long totalKopecks1 = h1 * 100 + l.kopeck;
    long long totalKopecks2 = h2 * 100 + r.kopeck;

    if (totalKopecks2 == 0) return 0;
    return (double)totalKopecks1 / totalKopecks2;
}

// ƒ≤À≈ÕÕﬂ 2: —ÛÏ‡ Ì‡ ◊ËÒÎÓ (ÔÓ‚ÂÚ‡∫ ÌÓ‚Û ÒÛÏÛ Money)
Money operator/(const Money& l, double n) {
    long long h1 = ((long long)l.hryvnia.getHigh() << 32) | l.hryvnia.getLow();
    long long totalKopecks = h1 * 100 + l.kopeck;

    long long resKopecks = 0;
    if (n != 0) resKopecks = totalKopecks / n;

    LongLong resH((long)((resKopecks / 100) >> 32), (unsigned long)((resKopecks / 100) & 0xFFFFFFFF));
    return Money(resH, (unsigned char)(resKopecks % 100));
}

Money operator*(const Money& l, double n) {
    long long h1 = ((long long)l.hryvnia.getHigh() << 32) | l.hryvnia.getLow();
    long long totalKopecks = h1 * 100 + l.kopeck;

    long long resKopecks = totalKopecks * n;

    LongLong resH((long)((resKopecks / 100) >> 32), (unsigned long)((resKopecks / 100) & 0xFFFFFFFF));
    return Money(resH, (unsigned char)(resKopecks % 100));
}

// --- 6 Œœ≈–¿÷≤… œŒ–≤¬ÕﬂÕÕﬂ ---
bool operator==(const Money& l, const Money& r) {
    return (l.hryvnia == r.hryvnia) && (l.kopeck == r.kopeck);
}

bool operator!=(const Money& l, const Money& r) {
    return !(l == r);
}

bool operator>(const Money& l, const Money& r) {
    if (l.hryvnia == r.hryvnia) return l.kopeck > r.kopeck;
    return l.hryvnia > r.hryvnia;
}

bool operator<(const Money& l, const Money& r) {
    if (l.hryvnia == r.hryvnia) return l.kopeck < r.kopeck;
    return l.hryvnia < r.hryvnia;
}

bool operator>=(const Money& l, const Money& r) {
    if (l.hryvnia == r.hryvnia) return l.kopeck >= r.kopeck;
    return l.hryvnia > r.hryvnia;
}

bool operator<=(const Money& l, const Money& r) {
    if (l.hryvnia == r.hryvnia) return l.kopeck <= r.kopeck;
    return l.hryvnia < r.hryvnia;
}

ostream& operator<<(ostream& out, const Money& obj) {
    out << string(obj);
    return out;
}

istream& operator>>(istream& in, Money& obj) {
    LongLong h; unsigned int k;
    cout << "Enter hryvnias:\n"; in >> h;
    cout << "Enter kopecks (0-99): "; in >> k;
    obj.setHryvnia(h); obj.setKopeck((unsigned char)k);
    return in;
}