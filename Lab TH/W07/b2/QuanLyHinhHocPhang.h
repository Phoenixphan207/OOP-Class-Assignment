    #pragma once

    #include <iostream>
    #include <climits>
    #include <fstream>
    #include <vector>
    #include <string>
    #include <cmath>
    #define PI 3.14

    using namespace std;

    class HinhHocPhang {
    public:
        virtual double dientich() const  = 0;
        virtual double chuvi() const = 0;

        virtual void doc(istream& is) = 0;
        virtual void ghi(ostream& os) const = 0;

        friend ostream& operator<<(ostream& os , const HinhHocPhang& tmp);
        friend istream& operator>>(istream& is , HinhHocPhang& tmp);
        virtual ~HinhHocPhang();
    };

    class HinhChuNhat : public HinhHocPhang{
    private: 
        double dai;
        double rong;
    public: 
        double chuvi() const override;
        double dientich() const override;

        void doc(istream& is) override;
        void ghi(ostream& os) const override;

        friend ostream& operator<<(ostream& os , const HinhChuNhat& tmp);
        friend istream& operator>>(istream& is , HinhChuNhat& tmp);
    };

    class HinhTron : public HinhHocPhang{
    private: 
        double r;
    public: 
        double chuvi() const override;
        double dientich() const override;

        void doc(istream& is) override;
        void ghi(ostream& os) const override;

        friend ostream& operator<<(ostream& os , const HinhTron& tmp);
        friend istream& operator>>(istream& is , HinhTron& tmp);
    }; 

    class TamGiac : public HinhHocPhang {
    private: 
        double a;
        double b;
        double c;
    public: 
        double chuvi() const override;
        double dientich() const override;

        void doc(istream& is) override;
        void ghi(ostream& os) const override;

        friend ostream& operator<<(ostream& os , const TamGiac& tmp);
        friend istream& operator>>(istream& is , TamGiac& tmp);
    };

    class ThangVuong : public HinhHocPhang {
    private: 
        double dl;
        double db;
        double h;
    public: 
        double chuvi() const override;
        double dientich() const override;

        void doc(istream& is) override;
        void ghi(ostream& os) const override;

        friend ostream& operator<<(ostream& os , const ThangVuong& tmp);
        friend istream& operator>>(istream& is , ThangVuong& tmp);
    };

    class QuanLyHinhHocPhang {
    private: 
        vector<HinhHocPhang*> ds;
    public: 
        friend ostream& operator<<(ostream& os , const QuanLyHinhHocPhang& tmp);
        friend istream& operator>>(istream& is , QuanLyHinhHocPhang& tmp);
        void input(const string& filename);
        void output();
        double tong_chu_vi();
        double tong_dien_tich();
        
        ~QuanLyHinhHocPhang();
    };
