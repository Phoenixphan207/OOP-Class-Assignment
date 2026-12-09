#ifndef HINHHOCPHANG_H
#define HINHHOCPHANG_H

#include <iostream>
#include <string>
#include <vector>
#include <cmath>

using namespace std;

class HinhHocPhang
{
public:
    HinhHocPhang() {}
    virtual ~HinhHocPhang() {}

    virtual float TinhDienTich();
};

float HinhHocPhang::TinhDienTich()
{
    return 0;
}

class HinhChuNhat : public HinhHocPhang
{
private:
    float chieuDai, chieuRong;

public:
    HinhChuNhat();
    HinhChuNhat(const float& cd, const float& cr);

    float TinhDienTich() override;
};

HinhChuNhat::HinhChuNhat()
{
    chieuDai = chieuRong = 0;
}

HinhChuNhat::HinhChuNhat(const float& cd, const float& cr)
{
    chieuDai = (cd == 0) ? 1 : abs(cd);
    chieuRong = (cr == 0) ? 1 : abs(cr);
}

float HinhChuNhat::TinhDienTich()
{
    return chieuDai * chieuRong;
}

const float PI = 3.14159f;

class HinhTron : public HinhHocPhang
{
private:
    float banKinh;

public:
    HinhTron();
    HinhTron(const float& bk);

    float TinhDienTich() override;
};

HinhTron::HinhTron()
{
    banKinh = 0;
}

HinhTron::HinhTron(const float& bk)
{
    banKinh = (bk == 0) ? 1 : abs(bk);
}

float HinhTron::TinhDienTich()
{
    return PI * banKinh * banKinh;
}

#endif