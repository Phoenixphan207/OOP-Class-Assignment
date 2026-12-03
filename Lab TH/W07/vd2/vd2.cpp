#include <iostream>
#include <string>
#include <cstdlib>

using namespace std;

class PhuongTien
{
protected:
    string _hang, _bienSo;

public:
    PhuongTien();
    PhuongTien(const string&, const string&);
    ~PhuongTien();

    friend istream& operator>>(istream&, PhuongTien&);
    friend ostream& operator<<(ostream&, const PhuongTien&);
};

class XeTai : public PhuongTien
{
private:
    double _taiTrong; 

public:
    XeTai();
    XeTai(const string&, const string&, const double&);
    ~XeTai();

    friend istream& operator>>(istream&, XeTai&);
    friend ostream& operator<<(ostream&, const XeTai&);
};

class XeMay : public PhuongTien
{
private:
    int _dungTich;
public:
    XeMay();
    XeMay(const string&, const string&, const int&);
    ~XeMay();

    friend istream& operator>>(istream&, XeMay&);
    friend ostream& operator<<(ostream&, const XeMay&);
};

PhuongTien::PhuongTien()
    : _hang(""), _bienSo("")
{
}

PhuongTien::PhuongTien(const string& hang, const string& bienSo)
    : _hang(hang), _bienSo(bienSo)
{
}

PhuongTien::~PhuongTien()
{
}

istream& operator>>(istream& is, PhuongTien& pt)
{
    is >> ws; // bỏ qua các khoảng trắng ở đầu
    getline(is, pt._hang, '('); // đọc đến dấu '(', bỏ dấu '('
    getline(is, pt._bienSo, ')'); // đọc đến dấu ')', bỏ dấu ')'
    while (!pt._hang.empty() && pt._hang.back() == ' ')
    {
        pt._hang.pop_back(); // xóa khoảng trắng thừa ở cuối
    }
    return is;
}

ostream& operator<<(ostream& os, const PhuongTien& pt)
{
    os << pt._hang << " (" << pt._bienSo << ")";
    return os;
}

XeTai::XeTai()
    : PhuongTien(), _taiTrong(0)
{
}

XeTai::XeTai(const string& hang, const string& bienSo, const double& taiTrong)
    : PhuongTien(hang, bienSo)
{
    _taiTrong = (taiTrong > 0) ? taiTrong : 0;
}

XeTai::~XeTai()
{
}
istream& operator>>(istream& is, XeTai& xt)
{
    is >> static_cast<PhuongTien&>(xt); 
    char c;
    is >> c >> xt._taiTrong >> c; 
    if (xt._taiTrong < 0)
    {
        xt._taiTrong = 0;
    }
    return is;
}

ostream& operator<<(ostream& os, const XeTai& xt)
{
    os << static_cast<const PhuongTien&>(xt); 
    os << " [" << xt._taiTrong << "]";
    return os;
}

XeMay::XeMay()
    : PhuongTien(), _dungTich(0)
{
}

XeMay::XeMay(const string& hang, const string& bienSo, const int& dungTich)
    : PhuongTien(hang, bienSo)
{
    _dungTich = (dungTich > 0) ? dungTich : 0;
}

XeMay::~XeMay()
{
}

istream& operator>>(istream& is, XeMay& xm)
{
    is >> static_cast<PhuongTien&>(xm); 
    char c;
    is >> c >> xm._dungTich >> c; 
    if (xm._dungTich < 0)
    {
        xm._dungTich = 0;
    }
    return is;
}

ostream& operator<<(ostream& os, const XeMay& xm)
{
    os << static_cast<const PhuongTien&>(xm); 
    os << " <" << xm._dungTich << ">";
    return os;
}

int main()
{
    XeMay xm;
    XeTai xt;
    cout << "Nhap xe may: ";
    cin >> xm;
    cout << "Nhap xe tai: ";
    cin >> xt;
    cout << xm << endl << xt << endl;
    system("pause");
    return 0;
}