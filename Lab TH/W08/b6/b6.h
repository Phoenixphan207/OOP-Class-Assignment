#pragma once 

#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>

using namespace std;

const double PI = 3.14159265358979;

class Hinh {
public:
    virtual ~Hinh() {}
    virtual string TenHinh() const = 0;
    virtual bool HopLe() const = 0;
    virtual void Xuat(ostream& os) const = 0;

    friend ostream& operator<<(ostream& os, const Hinh& h) {
        h.Xuat(os);
        return os;
    }
};

class HinhPhang : public Hinh {
public:
    virtual double ChuVi() const = 0;
    virtual double DienTich() const = 0;

    void Xuat(ostream& os) const override {
        os << fixed << setprecision(2);
        os << TenHinh() << " [P = " << ChuVi() << ", S = " << DienTich() << "]";
    }
};

class HinhKhoi : public Hinh {
public:
    virtual double DienTichXungQuanh() const = 0;
    virtual double TheTich() const = 0;

    void Xuat(ostream& os) const override {
        os << fixed << setprecision(2);
        os << TenHinh() << " [Sxq = " << DienTichXungQuanh() << ", V = " << TheTich() << "]";
    }
};

class HinhTron : public HinhPhang {
private:
    double r;
public:
    HinhTron(double r = 0) : r(r) {}

    bool HopLe() const override {
        return r > 0;
    }

    string TenHinh() const override {
        return "Hinh Tron";
    }

    double ChuVi() const override {
        if (!HopLe()) return -1;
        return 2 * PI * r;
    }

    double DienTich() const override {
        if (!HopLe()) return -1;
        return PI * r * r;
    }
};

class HinhTamGiacDeu : public HinhPhang {
private:
    double a;
public:
    HinhTamGiacDeu(double a = 0) : a(a) {}

    bool HopLe() const override {
        return a > 0;
    }

    string TenHinh() const override {
        return "Hinh Tam Giac Deu";
    }

    double ChuVi() const override {
        if (!HopLe()) return -1;
        return 3 * a;
    }

    double DienTich() const override {
        if (!HopLe()) return -1;
        return (sqrt(3.0) / 4.0) * a * a;
    }
};

class HinhChuNhat : public HinhPhang {
protected:
    double a;
    double b;
public:
    HinhChuNhat(double a = 0, double b = 0) : a(a), b(b) {}

    bool HopLe() const override {
        return a > 0 && b > 0;
    }

    string TenHinh() const override {
        return "Hinh Chu Nhat";
    }

    double ChuVi() const override {
        if (!HopLe()) return -1;
        return 2 * (a + b);
    }

    double DienTich() const override {
        if (!HopLe()) return -1;
        return a * b;
    }
};

class HinhVuong : public HinhChuNhat {
public:
    HinhVuong(double a = 0) : HinhChuNhat(a, a) {}

    string TenHinh() const override {
        return "Hinh Vuong";
    }
};

class HinhCau : public HinhKhoi {
private:
    double r;
public:
    HinhCau(double r = 0) : r(r) {}

    bool HopLe() const override {
        return r > 0;
    }

    string TenHinh() const override {
        return "Hinh Cau";
    }

    double DienTichXungQuanh() const override {
        if (!HopLe()) return -1;
        return 4 * PI * r * r;
    }

    double TheTich() const override {
        if (!HopLe()) return -1;
        return (4.0 / 3.0) * PI * r * r * r;
    }
};

class HinhHop : public HinhKhoi {
protected:
    double a;
    double b;
    double h;
public:
    HinhHop(double a = 0, double b = 0, double h = 0) : a(a), b(b), h(h) {}

    bool HopLe() const override {
        return a > 0 && b > 0 && h > 0;
    }

    string TenHinh() const override {
        return "Hinh Hop";
    }

    double DienTichXungQuanh() const override {
        if (!HopLe()) return -1;
        return 2 * (a + b) * h;
    }

    double TheTich() const override {
        if (!HopLe()) return -1;
        return a * b * h;
    }
};

class HinhLapPhuong : public HinhHop {
public:
    HinhLapPhuong(double a = 0) : HinhHop(a, a, a) {}

    string TenHinh() const override {
        return "Hinh Lap Phuong";
    }
};

class HinhTru : public HinhKhoi {
private:
    double r;
    double h;
public:
    HinhTru(double r = 0, double h = 0) : r(r), h(h) {}

    bool HopLe() const override {
        return r > 0 && h > 0;
    }

    string TenHinh() const override {
        return "Hinh Tru";
    }

    double DienTichXungQuanh() const override {
        if (!HopLe()) return -1;
        return 2 * PI * r * h;
    }

    double TheTich() const override {
        if (!HopLe()) return -1;
        return PI * r * r * h;
    }
};

class HinhNon : public HinhKhoi {
private:
    double r;
    double h;
public:
    HinhNon(double r = 0, double h = 0) : r(r), h(h) {}

    bool HopLe() const override {
        return r > 0 && h > 0;
    }

    string TenHinh() const override {
        return "Hinh Non";
    }

    double DienTichXungQuanh() const override {
        if (!HopLe()) return -1;
        double l = sqrt(r * r + h * h);
        return PI * r * l;
    }

    double TheTich() const override {
        if (!HopLe()) return -1;
        return (1.0 / 3.0) * PI * r * r * h;
    }
};
