#ifndef CONGTY_H
#define CONGTY_H

#include <iostream>
#include <string>

using namespace std;

class NhanVien {
protected:
    string ten;
    string dc;

public:
    NhanVien();
    NhanVien(string ten, string dc);

    friend istream& operator>>(istream& is, NhanVien& nv);
    friend ostream& operator<<(ostream& os, const NhanVien& nv);
};

class NhanVienThuKy : public NhanVien {
private:
    string cc;
    int bc;

public:
    NhanVienThuKy();
    NhanVienThuKy(string ten, string dc, string cc, int bc);

    bool laXuatSac() const;

    friend istream& operator>>(istream& is, NhanVienThuKy& nv);
    friend ostream& operator<<(ostream& os, const NhanVienThuKy& nv);
};

class NhanVienKyThuat : public NhanVien {
private:
    string cc;
    int sk;

public:
    NhanVienKyThuat();
    NhanVienKyThuat(string ten, string dc, string cc, int sk);

    bool laXuatSac() const;

    friend istream& operator>>(istream& is, NhanVienKyThuat& nv);
    friend ostream& operator<<(ostream& os, const NhanVienKyThuat& nv);
};

class CongTy {
private:
    NhanVienThuKy* dsTK;
    int nTK, capTK;

    NhanVienKyThuat* dsKT;
    int nKT, capKT;

    char* loai;
    int* idx;
    int n, cap;

    void growTK();
    void growKT();
    void growAll();

public:
    CongTy();
    ~CongTy();

    void themTK(const NhanVienThuKy& nv);
    void themKT(const NhanVienKyThuat& nv);
    void xuatXuatSac(ostream& os) const;

    friend istream& operator>>(istream& is, CongTy& ct);
    friend ostream& operator<<(ostream& os, const CongTy& ct);
};

#endif