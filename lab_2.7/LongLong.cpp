#include "LongLong.h"
#include <sstream>

LongLong::LongLong() : high(0), low(0) {}
LongLong::LongLong(long h, unsigned long l) : high(h), low(l) {}
LongLong::LongLong(const LongLong& r) : high(r.high), low(r.low) {}

LongLong& LongLong::operator=(const LongLong& r) {
    if (this != &r) {
        high = r.high;
        low = r.low;
    }
    return *this;
}

LongLong::operator string() const {
    stringstream sout;
    long long val = ((long long)high << 32) | low;
    sout << val;
    return sout.str();
}

LongLong& LongLong::operator++() {
    long long val = ((long long)high << 32) | low;
    val++;
    high = (long)(val >> 32);
    low = (unsigned long)(val & 0xFFFFFFFF);
    return *this;
}

LongLong LongLong::operator++(int) {
    LongLong temp(*this);
    long long val = ((long long)high << 32) | low;
    val++;
    high = (long)(val >> 32);
    low = (unsigned long)(val & 0xFFFFFFFF);
    return temp;
}

LongLong& LongLong::operator--() {
    long long val = ((long long)high << 32) | low;
    val--;
    high = (long)(val >> 32);
    low = (unsigned long)(val & 0xFFFFFFFF);
    return *this;
}

LongLong LongLong::operator--(int) {
    LongLong temp(*this);
    long long val = ((long long)high << 32) | low;
    val--;
    high = (long)(val >> 32);
    low = (unsigned long)(val & 0xFFFFFFFF);
    return temp;
}

LongLong operator+(const LongLong& l, const LongLong& r) {
    long long v1 = ((long long)l.high << 32) | l.low;
    long long v2 = ((long long)r.high << 32) | r.low;
    long long res = v1 + v2;
    return LongLong((long)(res >> 32), (unsigned long)(res & 0xFFFFFFFF));
}

LongLong operator-(const LongLong& l, const LongLong& r) {
    long long v1 = ((long long)l.high << 32) | l.low;
    long long v2 = ((long long)r.high << 32) | r.low;
    long long res = v1 - v2;
    return LongLong((long)(res >> 32), (unsigned long)(res & 0xFFFFFFFF));
}

LongLong operator*(const LongLong& l, const LongLong& r) {
    long long v1 = ((long long)l.high << 32) | l.low;
    long long v2 = ((long long)r.high << 32) | r.low;
    long long res = v1 * v2;
    return LongLong((long)(res >> 32), (unsigned long)(res & 0xFFFFFFFF));
}

LongLong operator/(const LongLong& l, const LongLong& r) {
    long long v1 = ((long long)l.high << 32) | l.low;
    long long v2 = ((long long)r.high << 32) | r.low;
    long long res = 0;
    if (v2 != 0) res = v1 / v2;
    return LongLong((long)(res >> 32), (unsigned long)(res & 0xFFFFFFFF));
}

// --- 6 ÎÏÅÐÀÖ²É ÏÎÐ²ÂÍßÍÍß ---
bool operator==(const LongLong& l, const LongLong& r) {
    return (l.high == r.high) && (l.low == r.low);
}

bool operator!=(const LongLong& l, const LongLong& r) {
    return !(l == r);
}

bool operator>(const LongLong& l, const LongLong& r) {
    long long v1 = ((long long)l.high << 32) | l.low;
    long long v2 = ((long long)r.high << 32) | r.low;
    return v1 > v2;
}

bool operator<(const LongLong& l, const LongLong& r) {
    long long v1 = ((long long)l.high << 32) | l.low;
    long long v2 = ((long long)r.high << 32) | r.low;
    return v1 < v2;
}

bool operator>=(const LongLong& l, const LongLong& r) {
    long long v1 = ((long long)l.high << 32) | l.low;
    long long v2 = ((long long)r.high << 32) | r.low;
    return v1 >= v2;
}

bool operator<=(const LongLong& l, const LongLong& r) {
    long long v1 = ((long long)l.high << 32) | l.low;
    long long v2 = ((long long)r.high << 32) | r.low;
    return v1 <= v2;
}
ostream& operator<<(ostream& out, const LongLong& obj) {
    out << string(obj);
    return out;
}

istream& operator>>(istream& in, LongLong& obj) {
    long h; unsigned long l;
    cout << "Enter high part (long): "; in >> h;
    cout << "Enter low part (unsigned long): "; in >> l;
    obj.setHigh(h); obj.setLow(l);
    return in;
}