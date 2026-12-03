#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>

using namespace std;

#define MAX 100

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

class QuanLyPhuongTien
{
private:
    XeMay _dsXM[MAX];
    XeTai _dsXT[MAX];
    int _nXM, _nXT;

public:
    QuanLyPhuongTien();

    bool Them(const XeMay&);
    bool Them(const XeTai&);

    friend istream& operator>>(istream&, QuanLyPhuongTien&);
    friend ostream& operator<<(ostream&, const QuanLyPhuongTien&);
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
    is >> ws;
    getline(is, pt._hang, '(');
    getline(is, pt._bienSo, ')');
    while (!pt._hang.empty() && pt._hang.back() == ' ')
    {
        pt._hang.pop_back();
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

QuanLyPhuongTien::QuanLyPhuongTien() : _nXM(0), _nXT(0)
{
}

bool QuanLyPhuongTien::Them(const XeMay& xm)
{
    if (_nXM >= MAX)
    {
        return false;
    }
    _dsXM[_nXM++] = xm;
    return true;
}

bool QuanLyPhuongTien::Them(const XeTai& xt)
{
    if (_nXT >= MAX)
    {
        return false;
    }
    _dsXT[_nXT++] = xt;
    return true;
}

istream& operator>>(istream& is, QuanLyPhuongTien& ql)
{
    string loai;
    while (is >> loai)
    {
        if (loai == "xm:")
        {
            XeMay xm;
            if (is >> xm)
            {
                ql.Them(xm);
            }
        }
        else if (loai == "xt:")
        {
            XeTai xt;
            if (is >> xt)
            {
                ql.Them(xt);
            }
        }
        else
        {
            getline(is, loai);
        }
    }
    return is;
}

ostream& operator<<(ostream& os, const QuanLyPhuongTien& ql)
{
    for (int i = 0; i < ql._nXM; i++)
    {
        os << "xm: " << ql._dsXM[i] << endl;
    }
    for (int i = 0; i < ql._nXT; i++)
    {
        os << "xt: " << ql._dsXT[i] << endl;
    }
    return os;
}

int main()
{
    QuanLyPhuongTien ql;
    ifstream fin("phuongtien.txt");
    if (!fin.is_open())
    {
        cout << "Khong mo duoc tep phuongtien.txt" << endl;
        system("pause");
        return 1;
    }
    fin >> ql;
    fin.close();

    ql.Them(XeMay("Suzuki", "59T1-246.80", 110));
    cout << ql;

    ofstream fout("output.txt");
    fout << ql;
    fout.close();
    system("pause");
    return 0;
}