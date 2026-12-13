#include "b4.h"

using namespace std;

NhanVien::NhanVien() {
    ten = "";
    dc = "";
}

NhanVien::NhanVien(string ten, string dc) {
    this->ten = ten;
    this->dc = dc;
}

bool NhanVien::hopLe() const {
    return !ten.empty() && !dc.empty();
}

void NhanVien::nhap(istream& is) {
    is >> ws;

    char c;
    getline(is , ten, '(');

    if (!ten.empty() && ten.back() == ' ') {
        ten.pop_back();
    }
    getline(is , dc , ')');
}

istream& operator>>(istream& is , NhanVien& nv) {
    nv.nhap(is);
    return is;
}

void NhanVien::xuat(ostream& os) const {
    os << ten << " " << "(" << dc << ")";
} 

ostream& operator<<(ostream& os , const NhanVien& tmp) {
    tmp.xuat(os);
    return os;
}

NhanVienThuKy::NhanVienThuKy() : NhanVien() {
    cc = "";
    bc = 0;
}
NhanVienThuKy::NhanVienThuKy(string ten, string dc, string cc, int bc) : NhanVien(ten, dc) {
    this->cc = cc;
    this->bc = bc;
}

bool NhanVienThuKy::hopLe() const { 
    return NhanVien::hopLe() && !cc.empty() && bc >= 0;
}

bool NhanVienThuKy::LaXuatSac() const{ 
    return bc >= 12;
}

void NhanVienThuKy::nhap(istream& is)  {
    NhanVien::nhap(is);

    char c;
    is >> c;
    getline(is , cc, ']');
    if (!cc.empty() && cc.back() == ' ') {
        cc.pop_back();
    }

    is >> c >> bc >> c;
}

void NhanVienThuKy::xuat(ostream& os) const {
    os << "nvtk: ";
    NhanVien::xuat(os);
    os << " [" << cc << "] " << "<" << bc << ">";
}

NhanVienKyThuat::NhanVienKyThuat() : NhanVien() {
    cc ="";
    sk = 0;
}

NhanVienKyThuat::NhanVienKyThuat(string ten, string dc, string cc, int sk) : NhanVien(ten, dc) {
    this->cc = cc;
    this->sk = sk;
}


bool NhanVienKyThuat::hopLe() const { 
    return NhanVien::hopLe() && !cc.empty() && sk >= 0;
}

bool NhanVienKyThuat::LaXuatSac() const{ 
    return sk >= 6;
}

void NhanVienKyThuat::nhap(istream& is)  {
    NhanVien::nhap(is);

    char c;
    is >> c;
    getline(is , cc, ']');
    if (!cc.empty() && cc.back() == ' ') {
        cc.pop_back();
    }

    is >> c >> sk >> c;
}

void NhanVienKyThuat::xuat(ostream& os) const {
    os << "nvkt: ";
    NhanVien::xuat(os);
    os << " [" << cc << "] " << "<" << sk << ">";
}


CongTy::CongTy() {
}

CongTy::~CongTy() {
    for (auto& i : ds) {
        delete i;
    }
    ds.clear();
}

void CongTy::ThemNhanVien(NhanVien* nv) {
    if (nv == nullptr || !nv->hopLe()) {
        delete nv;
        return;
    }

    ds.push_back(nv);
}

void CongTy::xuatXuatSac(ostream& os) const {
    for (auto& i : ds) {
        if (i->LaXuatSac()) {
            os << *i << endl;
        }
    }
}

istream& operator>>(istream& is , CongTy& ct) {
    string type = "";

    while (is >> type) {
        NhanVien* a = nullptr;
        if (type == "nvtk:") {
            a = new NhanVienThuKy;
            is >> *a;
        }
        else if (type == "nvkt:") {
            a =new NhanVienKyThuat;
            is >> *a;
        }
        else {
            return is;
        }
        ct.ThemNhanVien(a);
    }
    return is;
}

ostream& operator<<(ostream& os , const CongTy& ct) {
    for (NhanVien* i : ct.ds) {
        os << *i << endl;
    }
    return os;
}

