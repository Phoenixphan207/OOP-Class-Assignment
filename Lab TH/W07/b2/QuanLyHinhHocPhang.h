#pragma once

#include <iostream>
#include <climits>
#include <fstream>
#include <vector>
#include <string>
#include <cmath>
#define PI 3.14

using namespace std;

class HinhHocPhang {
public:
    virtual double dientich() const = 0;
    virtual double chuvi() const = 0;
    virtual bool hopLe() const = 0;

    virtual void doc(istream& is) = 0;
    virtual void ghi(ostream& os) const = 0;

    friend ostream& operator<<(ostream& os, const HinhHocPhang& tmp);
    friend istream& operator>>(istream& is, HinhHocPhang& tmp);
    virtual ~HinhHocPhang();
};

class HinhChuNhat : public HinhHocPhang {
private: 
    double dai;
    double rong;
public: 
    HinhChuNhat();
    HinhChuNhat(double d, double r);
    bool hopLe() const override;

    double chuvi() const override;
    double dientich() const override;

    void doc(istream& is) override;
    void ghi(ostream& os) const override;

    friend ostream& operator<<(ostream& os, const HinhChuNhat& tmp);
    friend istream& operator>>(istream& is, HinhChuNhat& tmp);
};

class HinhTron : public HinhHocPhang {
private: 
    double r;
public: 
    HinhTron();
    HinhTron(double bk);
    bool hopLe() const override;

    double chuvi() const override;
    double dientich() const override;

    void doc(istream& is) override;
    void ghi(ostream& os) const override;

    friend ostream& operator<<(ostream& os, const HinhTron& tmp);
    friend istream& operator>>(istream& is, HinhTron& tmp);
}; 

class HinhTamGiac : public HinhHocPhang {
private: 
    double a;
    double b;
    double c;
public: 
    HinhTamGiac();
    HinhTamGiac(double c1, double c2, double c3);
    bool hopLe() const override;

    double chuvi() const override;
    double dientich() const override;

    void doc(istream& is) override;
    void ghi(ostream& os) const override;

    friend ostream& operator<<(ostream& os, const HinhTamGiac& tmp);
    friend istream& operator>>(istream& is, HinhTamGiac& tmp);
};

class HinhThangVuong : public HinhHocPhang {
private: 
    double dl;
    double db;
    double h;
public: 
    HinhThangVuong();
    HinhThangVuong(double day_lon, double day_be, double chieu_cao);
    bool hopLe() const override;

    double chuvi() const override;
    double dientich() const override;

    void doc(istream& is) override;
    void ghi(ostream& os) const override;

    friend ostream& operator<<(ostream& os, const HinhThangVuong& tmp);
    friend istream& operator>>(istream& is, HinhThangVuong& tmp);
};

class QuanLyHinhHocPhang {
private: 
    vector<HinhChuNhat*> hcn;
    vector<HinhTron*> htr;
    vector<HinhTamGiac*> htg;
    vector<HinhThangVuong*> hthv;
    void xoaTatCa();
public: 
    friend ostream& operator<<(ostream& os, const QuanLyHinhHocPhang& tmp);
    friend istream& operator>>(istream& is, QuanLyHinhHocPhang& tmp);
    
    void them(HinhChuNhat* p);
    void them(HinhTron* p);
    void them(HinhTamGiac* p);
    void them(HinhThangVuong* p);

    void input(const string& filename);
    void output() const;
    double tong_chu_vi() const;
    double tong_dien_tich() const;
    
    ~QuanLyHinhHocPhang();
};