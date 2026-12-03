#pragma once

#include <iostream>
#include <fstream>
using namespace std;

class HinhChuNhat {
private: 
    double dai;
    double rong;
public: 
    double chuvi();
    double dientich();

    int get_role() {
        return 1;
    }

    friend ostream& operator<<(ostream& os , const HinhChuNhat& tmp);
    friend istream& operator>>(istream& is , HinhChuNhat& tmp);
};

class HinhTron{
private: 
    
};