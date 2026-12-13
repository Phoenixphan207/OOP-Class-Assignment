#pragma once 

#include <iostream>
#include <string>
#include <vector>


using namespace std;

class NhanVien {
protected:
    string ten;
    string dc;

public:
    NhanVien();
    NhanVien(string ten, string dc);
    virtual ~NhanVien() = default;

    virtual bool hopLe() const;
    virtual bool LaXuatSac() const = 0;

    virtual void nhap(istream&);
    virtual void xuat(ostream&) const;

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

    bool hopLe() const override;
    bool LaXuatSac() const override;

    void nhap(istream&) override;
    void xuat(ostream&) const override;

};

class NhanVienKyThuat : public NhanVien {
private:
    string cc;
    int sk;

public:
    NhanVienKyThuat();
    NhanVienKyThuat(string ten, string dc, string cc, int sk);

    bool hopLe() const override;
    bool LaXuatSac() const override;

    void nhap(istream&) override;
    void xuat(ostream&) const override;

};

class CongTy {
private:
    vector<NhanVien*> ds;

public:
    CongTy();
    ~CongTy();

    CongTy(const CongTy&) = delete;

    void ThemNhanVien(NhanVien* nv);
    void xuatXuatSac(ostream& os) const;

    friend istream& operator>>(istream& is, CongTy& ct);
    friend ostream& operator<<(ostream& os, const CongTy& ct);
};
