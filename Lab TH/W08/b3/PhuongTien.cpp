#include <iostream>
#include <string>
#include <vector>
#include <cmath>

using namespace std;

class PhuongTien
{
protected:
    string _hang, _bienSo;

public:
    PhuongTien(const string& hang, const string& bienSo)
        : _hang(hang), _bienSo(bienSo) {}
    virtual ~PhuongTien() { cout << "~PhuongTien() "; }

    virtual double TinhPhiGuiXe() const = 0;   /// thuần ảo
    virtual void Xuat(ostream& os) const;

    friend ostream& operator<<(ostream& os, const PhuongTien& pt);
};

void PhuongTien::Xuat(ostream& os) const
{
    os << _hang << " (" << _bienSo << ")";
}

ostream& operator<<(ostream& os, const PhuongTien& pt)
{
    pt.Xuat(os);   /// gọi Xuat của đối tượng thực sự
    return os;
}

class XeMay : public PhuongTien
{
private:
    int _dungTich;   /// đơn vị: cm3

public:
    XeMay(const string& hang, const string& bienSo, const int& dungTich)
        : PhuongTien(hang, bienSo), _dungTich(dungTich) {}
    ~XeMay() { cout << "~XeMay() "; }

    double TinhPhiGuiXe() const override
    {
        return (_dungTich <= 175) ? 5000 : 10000;
    }
    void Xuat(ostream& os) const override
    {
        PhuongTien::Xuat(os);
        os << " [" << _dungTich << " cm3]";
    }
};

class XeTai : public PhuongTien
{
private:
    double _taiTrong;   /// đơn vị: tấn

public:
    XeTai(const string& hang, const string& bienSo, const double& taiTrong)
        : PhuongTien(hang, bienSo), _taiTrong(taiTrong) {}
    ~XeTai() { cout << "~XeTai() "; }

    double TinhPhiGuiXe() const override
    {
        return (_taiTrong <= 2.5) ? 30000 : 50000;
    }
    void Xuat(ostream& os) const override
    {
        PhuongTien::Xuat(os);
        os << " [" << _taiTrong << " tan]";
    }
};

int main()
{
    /// không thể tạo đối tượng của lớp trừu tượng:
    /// PhuongTien pt("Honda", "59A1-123.45"); => lỗi biên dịch
    vector<PhuongTien*> ds;
    ds.push_back(new XeMay("Honda", "59A1-123.45", 125));
    ds.push_back(new XeTai("Hyundai", "51C-123.45", 3.5));
    ds.push_back(new XeMay("Yamaha", "59B2-678.90", 250));

    double tongPhi = 0;
    for (size_t i = 0; i < ds.size(); i++)
    {
        cout << *ds[i] << " - phi gui xe: "
             << ds[i]->TinhPhiGuiXe() << endl;
        tongPhi += ds[i]->TinhPhiGuiXe();
    }
    cout << "Tong phi gui xe: " << tongPhi << endl;

    for (size_t i = 0; i < ds.size(); i++)
    {
        delete ds[i];   /// gọi ~XeMay() / ~XeTai() rồi ~PhuongTien()
        cout << endl;
    }

    system("pause");
    return 0;
}
