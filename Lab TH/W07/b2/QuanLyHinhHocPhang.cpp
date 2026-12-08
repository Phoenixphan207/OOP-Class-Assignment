#include "QuanLyHinhHocPhang.h"

using namespace std;

ostream& operator<<(ostream& os, const HinhHocPhang& tmp) {
    tmp.ghi(os);
    return os;
}

istream& operator>>(istream& is, HinhHocPhang& tmp) {
    tmp.doc(is);
    return is;
}

HinhHocPhang::~HinhHocPhang() {
}

HinhChuNhat::HinhChuNhat() : dai(1), rong(1) {}

HinhChuNhat::HinhChuNhat(double d, double r) {
    if (d > 0 && r > 0) {
        dai = d;
        rong = r;
    } else {
        dai = 0;
        rong = 0;
    }
}

bool HinhChuNhat::hopLe() const {
    return dai > 0 && rong > 0;
}

void HinhChuNhat::doc(istream& is) {
    is >> ws;
    char c;
    double d = 0, r = 0;
    if (is >> d >> c >> r && d > 0 && r > 0) {
        dai = d;
        rong = r;
    } else {
        dai = 0;
        rong = 0;
    }
}

void HinhChuNhat::ghi(ostream& os) const {
    os << dai << "," << rong << "," << chuvi() << "," << dientich();
}

ostream& operator<<(ostream& os, const HinhChuNhat& tmp) {
    tmp.ghi(os);
    return os;
}

istream& operator>>(istream& is, HinhChuNhat& tmp) {
    tmp.doc(is);
    return is;
}

double HinhChuNhat::chuvi() const {
    return (dai + rong) * 2;
}

double HinhChuNhat::dientich() const {
    return dai * rong;
}

HinhTron::HinhTron() : r(1) {}

HinhTron::HinhTron(double bk) {
    r = (bk > 0) ? bk : 0;
}

bool HinhTron::hopLe() const {
    return r > 0;
}

double HinhTron::chuvi() const {
    return 2 * PI * r;
}

double HinhTron::dientich() const {
    return r * r * PI;
}

void HinhTron::doc(istream& is) {
    is >> ws;
    double bk = 0;
    if (is >> bk && bk > 0) {
        r = bk;
    } else {
        r = 0;
    }
}

void HinhTron::ghi(ostream& os) const {
    os << r << "," << chuvi() << "," << dientich();
}

ostream& operator<<(ostream& os, const HinhTron& tmp) {
    tmp.ghi(os);
    return os;
}

istream& operator>>(istream& is, HinhTron& tmp) {
    tmp.doc(is);
    return is;
}

HinhTamGiac::HinhTamGiac() : a(1), b(1), c(1) {}

HinhTamGiac::HinhTamGiac(double c1, double c2, double c3) {
    if (c1 > 0 && c2 > 0 && c3 > 0 && c1 + c2 > c3 && c1 + c3 > c2 && c2 + c3 > c1) {
        a = c1;
        b = c2;
        c = c3;
    } else {
        a = 0;
        b = 0;
        c = 0;
    }
}

bool HinhTamGiac::hopLe() const {
    return a > 0 && b > 0 && c > 0 && (a + b > c) && (a + c > b) && (b + c > a);
}

double HinhTamGiac::chuvi() const {
    return a + b + c;
}

double HinhTamGiac::dientich() const {
    if (!hopLe()) return 0;
    double p = chuvi() / 2.0;
    return sqrt(p * (p - a) * (p - b) * (p - c));
}

void HinhTamGiac::doc(istream& is) {
    is >> ws;
    char ch1 = 0, ch2 = 0;
    double c1 = 0, c2 = 0, c3 = 0;
    if (is >> c1 >> ch1 >> c2 >> ch2 >> c3 &&
        c1 > 0 && c2 > 0 && c3 > 0 && c1 + c2 > c3 && c1 + c3 > c2 && c2 + c3 > c1) {
        a = c1;
        b = c2;
        c = c3;
    } else {
        a = 0;
        b = 0;
        c = 0;
    }
}

void HinhTamGiac::ghi(ostream& os) const {
    os << a << "," << b << "," << c << "," << chuvi() << "," << dientich();
}

ostream& operator<<(ostream& os, const HinhTamGiac& tmp) {
    tmp.ghi(os);
    return os;
}

istream& operator>>(istream& is, HinhTamGiac& tmp) {
    tmp.doc(is);
    return is;
}

HinhThangVuong::HinhThangVuong() : dl(2), db(1), h(1) {}

HinhThangVuong::HinhThangVuong(double day_lon, double day_be, double chieu_cao) {
    if (day_lon > 0 && day_be > 0 && chieu_cao > 0 && day_lon > day_be) {
        dl = day_lon;
        db = day_be;
        h = chieu_cao;
    } else {
        dl = 0;
        db = 0;
        h = 0;
    }
}

bool HinhThangVuong::hopLe() const {
    return dl > 0 && db > 0 && h > 0 && dl > db;
}

double HinhThangVuong::chuvi() const {
    if (!hopLe()) return 0;
    double canh_xien = sqrt(h * h + (dl - db) * (dl - db));
    return dl + db + h + canh_xien;
}

double HinhThangVuong::dientich() const {
    if (!hopLe()) return 0;
    return ((dl + db) * h) / 2.0;
}

void HinhThangVuong::doc(istream& is) {
    is >> ws;
    char ch1 = 0, ch2 = 0;
    double day_lon = 0, day_be = 0, chieu_cao = 0;
    if (is >> day_lon >> ch1 >> day_be >> ch2 >> chieu_cao &&
        day_lon > 0 && day_be > 0 && chieu_cao > 0 && day_lon > day_be) {
        dl = day_lon;
        db = day_be;
        h = chieu_cao;
    } else {
        dl = 0;
        db = 0;
        h = 0;
    }
}

void HinhThangVuong::ghi(ostream& os) const {
    os << dl << "," << db << "," << h << "," << chuvi() << "," << dientich();
}

ostream& operator<<(ostream& os, const HinhThangVuong& tmp) {
    tmp.ghi(os);
    return os;
}

istream& operator>>(istream& is, HinhThangVuong& tmp) {
    tmp.doc(is);
    return is;
}

void QuanLyHinhHocPhang::xoaTatCa() {
    for (auto i : hcn) delete i;
    for (auto i : htr) delete i;
    for (auto i : htg) delete i;
    for (auto i : hthv) delete i;

    hcn.clear();
    htr.clear();
    htg.clear();
    hthv.clear();
}

void QuanLyHinhHocPhang::them(HinhChuNhat* p) {
    if (p && p->hopLe()) hcn.push_back(p);
    else delete p;
}

void QuanLyHinhHocPhang::them(HinhTron* p) {
    if (p && p->hopLe()) htr.push_back(p);
    else delete p;
}

void QuanLyHinhHocPhang::them(HinhTamGiac* p) {
    if (p && p->hopLe()) htg.push_back(p);
    else delete p;
}

void QuanLyHinhHocPhang::them(HinhThangVuong* p) {
    if (p && p->hopLe()) hthv.push_back(p);
    else delete p;
}

void QuanLyHinhHocPhang::input(const string& filename) {
    ifstream fin(filename);
    if (!fin) {
        cout << "Cannot open file path" << endl;
        return;
    }
    fin >> *this;
    fin.close();
}

istream& operator>>(istream& is, QuanLyHinhHocPhang& tmp) {
    tmp.xoaTatCa();
    string type;
    
    while (is >> type) {
        if (type == "hcn:") { 
            HinhChuNhat* p = new HinhChuNhat;
            is >> *p;
            tmp.them(p);
        } else if (type == "htr:") { 
            HinhTron* p = new HinhTron;
            is >> *p;
            tmp.them(p);
        } else if (type == "htg:") { 
            HinhTamGiac* p = new HinhTamGiac;
            is >> *p;
            tmp.them(p);
        } else if (type == "hthv:") { 
            HinhThangVuong* p = new HinhThangVuong;
            is >> *p;
            tmp.them(p);
        }
    }
    return is;
}

ostream& operator<<(ostream& os, const QuanLyHinhHocPhang& tmp) {
    os << "So luong HinhChuNhat: " << tmp.hcn.size() << endl;
    os << "So luong HinhTron: " << tmp.htr.size() << endl;
    os << "So luong HinhTamGiac: " << tmp.htg.size() << endl;
    os << "So luong HinhThangVuong: " << tmp.hthv.size() << endl;

    os << "Tong dien tich: " << tmp.tong_dien_tich() << endl;
    os << "Tong chu vi: " << tmp.tong_chu_vi() << endl;
    return os;
}

void QuanLyHinhHocPhang::output() const {
    cout << *this;
}

double QuanLyHinhHocPhang::tong_chu_vi() const {
    double tong = 0.0;
    for (auto i : hcn) tong += i->chuvi();
    for (auto i : htr) tong += i->chuvi();
    for (auto i : htg) tong += i->chuvi();
    for (auto i : hthv) tong += i->chuvi();
    return tong;
}

double QuanLyHinhHocPhang::tong_dien_tich() const {
    double tong = 0.0;
    for (auto i : hcn) tong += i->dientich();
    for (auto i : htr) tong += i->dientich();
    for (auto i : htg) tong += i->dientich();
    for (auto i : hthv) tong += i->dientich();
    return tong;
}

QuanLyHinhHocPhang::~QuanLyHinhHocPhang() {
    xoaTatCa();
}