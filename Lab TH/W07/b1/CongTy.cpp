#include "CongTy.h"

NhanVien::NhanVien() : ten(""), dc("") {}

NhanVien::NhanVien(string ten, string dc) : ten(ten), dc(dc) {}

istream& operator>>(istream& is, NhanVien& nv) {
    getline(is >> ws, nv.ten, '(');
    if (!nv.ten.empty() && nv.ten.back() == ' ') {
        nv.ten.pop_back();
    }
    getline(is, nv.dc, ')');
    return is;
}

ostream& operator<<(ostream& os, const NhanVien& nv) {
    os << nv.ten << " (" << nv.dc << ")";
    return os;
}

NhanVienThuKy::NhanVienThuKy() : NhanVien(), cc(""), bc(0) {}

NhanVienThuKy::NhanVienThuKy(string ten, string dc, string cc, int bc)
    : NhanVien(ten, dc), cc(cc), bc(bc) {}

bool NhanVienThuKy::laXuatSac() const {
    return bc >= 12;
}

istream& operator>>(istream& is, NhanVienThuKy& nv) {
    is >> (NhanVien&)nv;

    string tmp;
    getline(is, tmp, '[');
    getline(is, nv.cc, ']');
    getline(is, tmp, '<');
    is >> nv.bc;
    getline(is, tmp, '>');
    return is;
}

ostream& operator<<(ostream& os, const NhanVienThuKy& nv) {
    os << "nvtk: " << (const NhanVien&)nv
       << " [" << nv.cc << "] <" << nv.bc << ">";
    return os;
}

NhanVienKyThuat::NhanVienKyThuat() : NhanVien(), cc(""), sk(0) {}

NhanVienKyThuat::NhanVienKyThuat(string ten, string dc, string cc, int sk)
    : NhanVien(ten, dc), cc(cc), sk(sk) {}

bool NhanVienKyThuat::laXuatSac() const {
    return sk >= 6;
}

istream& operator>>(istream& is, NhanVienKyThuat& nv) {
    is >> (NhanVien&)nv;

    string tmp;
    getline(is, tmp, '[');
    getline(is, nv.cc, ']');
    getline(is, tmp, '<');
    is >> nv.sk;
    getline(is, tmp, '>');
    return is;
}

ostream& operator<<(ostream& os, const NhanVienKyThuat& nv) {
    os << "nvkt: " << (const NhanVien&)nv
       << " [" << nv.cc << "] <" << nv.sk << ">";
    return os;
}

CongTy::CongTy() {
    nTK = 0;
    capTK = 10;
    dsTK = new NhanVienThuKy[capTK];

    nKT = 0;
    capKT = 10;
    dsKT = new NhanVienKyThuat[capKT];

    n = 0;
    cap = 20;
    loai = new char[cap];
    idx = new int[cap];
}

CongTy::~CongTy() {
    delete[] dsTK;
    delete[] dsKT;
    delete[] loai;
    delete[] idx;
}

void CongTy::growTK() {
    capTK *= 2;
    NhanVienThuKy* a = new NhanVienThuKy[capTK];
    for (int i = 0; i < nTK; i++) a[i] = dsTK[i];
    delete[] dsTK;
    dsTK = a;
}

void CongTy::growKT() {
    capKT *= 2;
    NhanVienKyThuat* a = new NhanVienKyThuat[capKT];
    for (int i = 0; i < nKT; i++) a[i] = dsKT[i];
    delete[] dsKT;
    dsKT = a;
}

void CongTy::growAll() {
    cap *= 2;
    char* a = new char[cap];
    int* b = new int[cap];
    for (int i = 0; i < n; i++) {
        a[i] = loai[i];
        b[i] = idx[i];
    }
    delete[] loai;
    delete[] idx;
    loai = a;
    idx = b;
}

void CongTy::themTK(const NhanVienThuKy& nv) {
    if (nTK == capTK) growTK();
    if (n == cap) growAll();

    dsTK[nTK] = nv;
    loai[n] = 'T';
    idx[n] = nTK;

    nTK++;
    n++;
}

void CongTy::themKT(const NhanVienKyThuat& nv) {
    if (nKT == capKT) growKT();
    if (n == cap) growAll();

    dsKT[nKT] = nv;
    loai[n] = 'K';
    idx[n] = nKT;

    nKT++;
    n++;
}

void CongTy::xuatXuatSac(ostream& os) const {
    os << "=== DANH SACH NHAN VIEN XUAT SAC ===" << endl;
    for (int i = 0; i < n; i++) {
        int k = idx[i];
        if (loai[i] == 'K') {
            if (dsKT[k].laXuatSac()) os << dsKT[k] << endl;
        } else {
            if (dsTK[k].laXuatSac()) os << dsTK[k] << endl;
        }
    }
}

istream& operator>>(istream& is, CongTy& ct) {
    string s;
    while (getline(is >> ws, s, ':')) {
        if (s == "nvkt") {
            NhanVienKyThuat nv;
            is >> nv;
            ct.themKT(nv);
        } else if (s == "nvtk") {
            NhanVienThuKy nv;
            is >> nv;
            ct.themTK(nv);
        }
    }
    return is;
}

ostream& operator<<(ostream& os, const CongTy& ct) {
    for (int i = 0; i < ct.n; i++) {
        int k = ct.idx[i];
        if (ct.loai[i] == 'K') os << ct.dsKT[k];
        else os << ct.dsTK[k];

        if (i < ct.n - 1) os << endl;
    }
    return os;
}