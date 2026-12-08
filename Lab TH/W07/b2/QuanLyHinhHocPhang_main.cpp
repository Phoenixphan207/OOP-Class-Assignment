#include "QuanLyHinhHocPhang.h"
#include <iomanip>

using namespace std;

int main() {
    cout << fixed << setprecision(2);

    QuanLyHinhHocPhang ql;
    ql.input("hhp.txt");
    ql.output();

    return 0;
}