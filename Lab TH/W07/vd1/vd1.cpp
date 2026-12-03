#include <iostream>
#include <string>

using namespace std;

class PhuongTien
{
protected:
    string _hang, _bienSo;

public:
    PhuongTien();
    PhuongTien(const string&, const string&);
    ~PhuongTien();

    void Xuat(ostream&) const;
};

class XeTai : public PhuongTien
{
private:
    double _taiTrong; // đơn vị: tấn

public:
    XeTai(const string&, const string&, const double&);
    ~XeTai();

    void Xuat(ostream&) const;
};

PhuongTien::PhuongTien()
{
    cout << "PhuongTien() ";
}

PhuongTien::PhuongTien(const string& hang, const string& bienSo)
    : _hang(hang), _bienSo(bienSo)
{
    cout << "PhuongTien(hang, bienSo) ";
}

PhuongTien::~PhuongTien()
{
    cout << "~PhuongTien() ";
}

void PhuongTien::Xuat(ostream& os) const
{
    os << _hang << " (" << _bienSo << ")";
}

XeTai::XeTai(const string& hang, const string& bienSo, const double& taiTrong)
    : PhuongTien(hang, bienSo)
{
    cout << "XeTai(hang, bienSo, taiTrong)" << endl;
    _taiTrong = (taiTrong > 0) ? taiTrong : 0;
}

XeTai::~XeTai()
{
    cout << "~XeTai() ";
}

void XeTai::Xuat(ostream& os) const
{
    PhuongTien::Xuat(os);
    os << " [" << _taiTrong << "]";
}

int main()
{
    {
        XeTai xt("Hyundai", "51C-123.45", 2.5);
        xt.Xuat(cout);
        cout << endl;
    }
    cout << endl;
    system("pause");
    return 0;
}