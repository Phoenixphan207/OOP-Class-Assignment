#include "HinhHocPhang.h"

int main()
{
    /// sử dụng con trỏ
    HinhHocPhang* hhp = new HinhHocPhang();
    HinhChuNhat* hcn = new HinhChuNhat(34, 56.8);
    HinhTron* ht = new HinhTron(73.9);
    cout << hhp->TinhDienTich() << "\t" << hcn->TinhDienTich()
         << "\t" << ht->TinhDienTich();
    cout << endl;
    /// vì HinhChuNhat là một loại HinhHocPhang nên con trỏ
    /// kiểu HinhHocPhang* có thể trỏ đến đối tượng HinhChuNhat
    delete hhp;
    hhp = hcn;
    cout << hhp->TinhDienTich() << endl;

    /// hhp và hcn cùng trỏ đến một đối tượng nên chỉ delete một lần
    delete hcn;
    delete ht;

    cout << endl << endl;
    system("pause");
    return 0;
}
