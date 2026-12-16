#include "HinhHocPhang.h"
#include <cmath>
#include <limits>

using namespace std;

ostream& operator<<(ostream& os, const HinhHocPhang& tmp) {
    tmp.ghi(os);
    return os;
}

istream& operator>>(istream& is, HinhHocPhang& tmp) {
    tmp.doc(is);
    return is;
}

HinhChuNhat::HinhChuNhat() : dai(0), rong(0) {}

HinhChuNhat::HinhChuNhat(double d, double r) : dai(d), rong(r) {}

bool HinhChuNhat::hopLe() const {
    return dai > 0 && rong > 0;
}

double HinhChuNhat::chuvi() const {
    if (hopLe()) {
        return (dai + rong) * 2;
    }
    return -1;
}

double HinhChuNhat::dientich() const {
    if (hopLe()) {
        return dai * rong;
    }
    return -1;
}

void HinhChuNhat::doc(istream& is) {
    is >> ws;
    char c = 0;
    if (!(is >> dai >> c >> rong) || c != ',') {
        is.clear();
        is.ignore(numeric_limits<streamsize>::max(), '\n');
        dai = -1;
        rong = -1;
    }
}

void HinhChuNhat::ghi(ostream& os) const {
    os << "hcn: " << dai << "," << rong << "," << chuvi() << "," << dientich() << endl;
}


string HinhChuNhat::loai_hinh() const {
    return "hcn";
}

HinhTron::HinhTron() : r(0) {}

HinhTron::HinhTron(double bk) : r(bk) {}

bool HinhTron::hopLe() const {
    return r > 0;
}

double HinhTron::chuvi() const {
    if (hopLe()) {
        return 2 * PI * r;
    }
    return -1;
}

double HinhTron::dientich() const {
    if (hopLe()) {
        return PI * r * r;
    }
    return -1;
}

void HinhTron::doc(istream& is) {
    is >> ws;
    if (!(is >> r)) {
        is.clear();
        is.ignore(numeric_limits<streamsize>::max(), '\n');
        r = -1;
    }
}

void HinhTron::ghi(ostream& os) const {
    os << "htr: " << r << "," << chuvi() << "," << dientich() << endl;
}

string HinhTron::loai_hinh() const {
    return "htr";
}

HinhTamGiac::HinhTamGiac() : a(0), b(0), c(0) {}

HinhTamGiac::HinhTamGiac(double c1, double c2, double c3) : a(c1), b(c2), c(c3) {}

bool HinhTamGiac::hopLe() const {
    return (a > 0 && b > 0 && c > 0 && a + b > c && b + c > a && c + a > b);
}

double HinhTamGiac::chuvi() const {
    if (hopLe()) {
        return a + b + c;
    }
    return -1;
}

double HinhTamGiac::dientich() const {
    if (!hopLe()) {
        return -1;
    }
    double p = chuvi() / 2.0;
    return sqrt(p * (p - a) * (p - b) * (p - c));
}

void HinhTamGiac::doc(istream& is) {
    is >> ws;
    char s1 = 0, s2 = 0;
    if (!(is >> a >> s1 >> b >> s2 >> c) || s1 != ',' || s2 != ',') {
        is.clear();
        is.ignore(numeric_limits<streamsize>::max(), '\n');
        a = b = c = -1;
    }
}

void HinhTamGiac::ghi(ostream& os) const {
    os << "htg: " << a << "," << b << "," << c << "," << chuvi() << "," << dientich() << endl;
}

string HinhTamGiac::loai_hinh() const {
    return "htg";
}

HinhThangVuong::HinhThangVuong() : dl(0), db(0), h(0) {}

HinhThangVuong::HinhThangVuong(double day_lon, double day_be, double chieu_cao)
    : dl(day_lon), db(day_be), h(chieu_cao) {}

bool HinhThangVuong::hopLe() const {
    return dl > 0 && db > 0 && dl >= db && h > 0;
}

double HinhThangVuong::chuvi() const {
    if (!hopLe()) {
        return -1;
    }
    double canh_xien = sqrt(h * h + (dl - db) * (dl - db));
    return dl + db + h + canh_xien;
}

double HinhThangVuong::dientich() const {
    if (!hopLe()) {
        return -1;
    }
    return ((dl + db) * h) / 2.0;
}

string HinhThangVuong::loai_hinh() const {
    return "hthv";
}

void HinhThangVuong::doc(istream& is) {
    is >> ws;
    char c1 = 0, c2 = 0;
    if (!(is >> dl >> c1 >> db >> c2 >> h) || c1 != ',' || c2 != ',') {
        is.clear();
        is.ignore(numeric_limits<streamsize>::max(), '\n');
        dl = db = h = -1;
    }
}

void HinhThangVuong::ghi(ostream& os) const {
    os << "hthv: " << dl << "," << db << "," << h << "," << chuvi() << "," << dientich() << endl;
}

QuanLyHinhHocPhang::~QuanLyHinhHocPhang() {
    for (auto i : ds) {
        delete i;
    }
    ds.clear();
}

void QuanLyHinhHocPhang::them(HinhHocPhang* p) {
    if (p == nullptr) {
        return;
    }
    if (!p->hopLe()) {
        delete p;
        return;
    }
    ds.push_back(p);
}

double QuanLyHinhHocPhang::tong_chu_vi() const {
    double res = 0;
    for (auto i : ds) {
        if (i != nullptr && i->hopLe()) {
            res += i->chuvi();
        }
    }
    return res;
}

double QuanLyHinhHocPhang::tong_dien_tich() const {
    double res = 0;
    for (auto i : ds) {
        if (i != nullptr && i->hopLe()) {
            res += i->dientich();
        }
    }
    return res;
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

void QuanLyHinhHocPhang::output() const {
    cout << *this;
}

istream& operator>>(istream& is, QuanLyHinhHocPhang& tmp) {
    for (auto i : tmp.ds) {
        delete i;
    }
    tmp.ds.clear();

    string type = "";
    while (is >> type) {
        HinhHocPhang* p = nullptr;
        if (type == "hcn:") {
            p = new HinhChuNhat;
            is >> *p;
        }
        else if (type == "htr:") {
            p = new HinhTron;
            is >> *p;
        }
        else if (type == "htg:") {
            p = new HinhTamGiac;
            is >> *p;
        }
        else if (type == "hthv:") {
            p = new HinhThangVuong;
            is >> *p;
        }
        else {
            is.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        tmp.them(p);
    }
    return is;
}

ostream& operator<<(ostream& os, const QuanLyHinhHocPhang& tmp) {
    int hcn = 0;
    int htr = 0;
    int htg = 0;
    int hthv = 0;
    for (auto i : tmp.ds) {
        if (i == nullptr) continue;
        if (i->loai_hinh() == "hcn") hcn++;
        else if (i->loai_hinh() == "htr") htr++;
        else if (i->loai_hinh() == "htg") htg++;
        else if (i->loai_hinh() == "hthv") hthv++;
    }

    os << "So luong Hinh Chu Nhat: " << hcn << endl;
    os << "So luong Hinh Tron: " << htr << endl;
    os << "So luong Hinh TamGiac: " << htg << endl;
    os << "So luong Hinh ThangVuong: " << hthv << endl;

    os << "Tong dien tich: " << tmp.tong_dien_tich() << endl;
    os << "Tong chu vi: " << tmp.tong_chu_vi() << endl;
    return os;
}