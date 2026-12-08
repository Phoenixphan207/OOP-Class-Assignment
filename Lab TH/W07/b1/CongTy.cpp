#include "CongTy.h"

NhanVien::NhanVien() : ten(""), dc("") {}

NhanVien::NhanVien(string ten, string dc) : ten(ten), dc(dc) {}

bool NhanVien::hopLe() const {
    return !ten.empty() && !dc.empty();
}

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

bool NhanVienThuKy::hopLe() const {
    return NhanVien::hopLe() && !cc.empty() && bc >= 0;
}

bool NhanVienThuKy::laXuatSac() const {
    return hopLe() && bc >= 12;
}

istream& operator>>(istream& is, NhanVienThuKy& nv) {
    is >> (NhanVien&)nv;

    string tmp;
    getline(is, tmp, '[');
    getline(is, nv.cc, ']');
    getline(is, tmp, '<');
    if (!(is >> nv.bc)) {
        is.clear();
        nv.bc = -1;
    }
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

bool NhanVienKyThuat::hopLe() const {
    return NhanVien::hopLe() && !cc.empty() && sk >= 0;
}

bool NhanVienKyThuat::laXuatSac() const {
    return hopLe() && sk >= 6;
}

istream& operator>>(istream& is, NhanVienKyThuat& nv) {
    is >> (NhanVien&)nv;

    string tmp;
    getline(is, tmp, '[');
    getline(is, nv.cc, ']');
    getline(is, tmp, '<');
    if (!(is >> nv.sk)) {
        is.clear();
        nv.sk = -1;
    }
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

CongTy::CongTy(const CongTy& other) {
    nTK = other.nTK;
    capTK = other.capTK;
    dsTK = new NhanVienThuKy[capTK];
    for (int i = 0; i < nTK; i++) dsTK[i] = other.dsTK[i];

    nKT = other.nKT;
    capKT = other.capKT;
    dsKT = new NhanVienKyThuat[capKT];
    for (int i = 0; i < nKT; i++) dsKT[i] = other.dsKT[i];

    n = other.n;
    cap = other.cap;
    loai = new char[cap];
    idx = new int[cap];
    for (int i = 0; i < n; i++) {
        loai[i] = other.loai[i];
        idx[i] = other.idx[i];
    }
}

CongTy& CongTy::operator=(const CongTy& other) {
    if (this == &other) return *this;

    clear();

    nTK = other.nTK;
    capTK = other.capTK;
    dsTK = new NhanVienThuKy[capTK];
    for (int i = 0; i < nTK; i++) dsTK[i] = other.dsTK[i];

    nKT = other.nKT;
    capKT = other.capKT;
    dsKT = new NhanVienKyThuat[capKT];
    for (int i = 0; i < nKT; i++) dsKT[i] = other.dsKT[i];

    n = other.n;
    cap = other.cap;
    loai = new char[cap];
    idx = new int[cap];
    for (int i = 0; i < n; i++) {
        loai[i] = other.loai[i];
        idx[i] = other.idx[i];
    }

    return *this;
}

void CongTy::clear() {
    delete[] dsTK;
    delete[] dsKT;
    delete[] loai;
    delete[] idx;
}

CongTy::~CongTy() {
    clear();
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
    if (!nv.hopLe()) return;

    if (nTK == capTK) growTK();
    if (n == cap) growAll();

    dsTK[nTK] = nv;
    loai[n] = 'T';
    idx[n] = nTK;

    nTK++;
    n++;
}

void CongTy::themKT(const NhanVienKyThuat& nv) {
    if (!nv.hopLe()) return;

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
        } else {
            getline(is, s);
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