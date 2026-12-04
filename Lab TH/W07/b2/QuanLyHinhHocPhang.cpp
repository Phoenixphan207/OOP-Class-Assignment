#include "QuanLyHinhHocPhang.h"

using namespace std;


ostream& operator<<(ostream& os , const HinhHocPhang& tmp) {
    tmp.ghi(os);
    return os;
}

istream& operator>>(istream& is , HinhHocPhang& tmp) {
    tmp.doc(is);
    return is;
}

HinhHocPhang::~HinhHocPhang() {
}

void HinhChuNhat::doc(istream& is) {
    is >> ws;
    char c;

    is >> dai >> c >> rong;
}

void HinhChuNhat::ghi(ostream& os) const {
    os << dai << "," << rong << "," << chuvi() << "," << dientich();
}

ostream& operator<<(ostream& os , const HinhChuNhat& tmp) {
    tmp.ghi(os);
    return os;
}

istream& operator>>(istream& is , HinhChuNhat& tmp) {
    tmp.doc(is);
    return is;
}

double HinhChuNhat::chuvi() const {
    return (dai + rong) * 2;
}

double HinhChuNhat::dientich() const {
    return dai* rong;
}

double HinhTron::chuvi() const  {
    return 2 * PI * r;
}

double HinhTron::dientich() const {
    return r *r * PI;
}

void HinhTron::doc(istream& is) {
    is >> ws;
    is >> r;
}

void HinhTron::ghi(ostream& os) const {
    os << r << "," << chuvi() << "," << dientich();
}

ostream& operator<<(ostream& os , const HinhTron& tmp) {
    tmp.ghi(os);
    return os;

}
istream& operator>>(istream& is , HinhTron& tmp) {
    tmp.doc(is);
    return is;
}

double TamGiac::chuvi() const {
    return a + b + c;
}

double TamGiac::dientich() const {
    double p = chuvi() / 2.0;
    return sqrt(p * (p - a) * (p - b) * (p - c));
}

void TamGiac::doc(istream& is) {
    is >> ws;
    char ch1 = 0;
    char ch2 = 0;
    is >> a >> ch1 >> b >> ch2 >> c;
}

void TamGiac::ghi(ostream& os) const {
    os << a << "," << b << "," << c << "," << chuvi() << "," << dientich();
}

ostream& operator<<(ostream& os, const TamGiac& tmp) {
    tmp.ghi(os);
    return os;
}

istream& operator>>(istream& is, TamGiac& tmp) {
    tmp.doc(is);
    return is;
}

double ThangVuong::chuvi() const {
    double canh_xien = sqrt(h * h + (dl - db) * (dl - db));
    return dl + db + h + canh_xien;
}

double ThangVuong::dientich() const {
    return ((dl + db) * h) / 2.0;
}

void ThangVuong::doc(istream& is) {
    is >> ws;
    char ch1 = 0;
    char ch2 = 0;
    is >> dl >> ch1 >> db >> ch2 >> h;
}

void ThangVuong::ghi(ostream& os) const {
    os << dl << "," << db << "," << h << "," << chuvi() << "," << dientich();
}

ostream& operator<<(ostream& os, const ThangVuong& tmp) {
    tmp.ghi(os);
    return os;
}

istream& operator>>(istream& is, ThangVuong& tmp) {
    tmp.doc(is);
    return is;
    return is;
}


