#include <fstream>
#include <sstream>
#include "CongTy.h"

int main() {
    CongTy ct;

    ifstream fin("input.txt");
    if (!fin.is_open()) {
        cerr << "Khong mo duoc input.txt!" << endl;
        return 1;
    }
    fin >> ct;
    fin.close();

    cout << "=== DANH SACH DOC TU INPUT.TXT ===" << endl;
    cout << ct << endl << endl;

    ct.themKT(NhanVienKyThuat("Do Minh F", "Can Tho", "Co Khi", 8));
    ct.themTK(NhanVienThuKy("Vo Thi G", "Binh Duong", "Nhat", 14));

    NhanVienKyThuat nvktMoi;
    stringstream ss1("Vu Van H (Dong Nai) [Tu Dong Hoa] <3>");
    ss1 >> nvktMoi;
    ct.themKT(nvktMoi);

    NhanVienThuKy nvtkMoi;
    stringstream ss2("Bui Thi I (Vung Tau) [Han] <12>");
    ss2 >> nvtkMoi;
    ct.themTK(nvtkMoi);

    cout << "=== DANH SACH SAU KHI THEM NHAN VIEN MOI ===" << endl;
    cout << ct << endl << endl;

    ct.xuatXuatSac(cout);
    cout << endl;

    ofstream fout("output.txt");
    if (!fout.is_open()) {
        cerr << "Khong mo duoc output.txt!" << endl;
        return 1;
    }
    fout << ct;
    fout.close();

    cout << "Da ghi danh sach ra output.txt thanh cong!" << endl;

    return 0;
}