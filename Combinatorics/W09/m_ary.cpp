#include <iostream>
#include <vector>

using namespace std;


int main() {
    int Q = 0;
    cin >> Q;

    vector<vector<int>> res;

    while (Q --) {
        int m, x;
        string type = "";
        cin >> m >> type >> x;

        vector<int> ketqua;
        long long n = 0;
        long long i = 0;
        long long l = 0;
        if (m == 1) {
            if (type == "DINH" && x >= 1) {
                n = x;
                i = x - 1;
                l = 1;
                ketqua.push_back(n);
                ketqua.push_back(i);
                ketqua.push_back(l);
            }
            else if (type == "TRONG" && x >= 0) {
                n = x + 1;
                i = x;
                l = 1;
                ketqua.push_back(n);
                ketqua.push_back(i);
                ketqua.push_back(l);
            }
            else {
                ketqua.push_back(-1);
            }
        }
        else if (type == "DINH") {
            if (x >= 1 && (x-1) % m == 0) {
                n = x;
                i = (x-1) / m;
                l = n - i;
                ketqua.push_back(n);
                ketqua.push_back(i);
                ketqua.push_back(l);
            }
            else {
                ketqua.push_back(-1);
            }
        }
        else if (type == "TRONG") {
            if (x >= 0) {
                n = m*x + 1;
                i = x;
                l = (m-1)*x + 1;
                ketqua.push_back(n);
                ketqua.push_back(i);
                ketqua.push_back(l);
            }
            else ketqua.push_back(-1);
        }
        else  {
            if (x >= 1 && (x-1) %(m-1) == 0) {
                l = x;
                i = (x-1)/(m-1);
                n = i + l;
                ketqua.push_back(n);
                ketqua.push_back(i);
                ketqua.push_back(l);
            }
            else ketqua.push_back(-1);
        }
        res.push_back(ketqua);
        
    }

    for (auto i : res) {
        for (auto j : i) {
            cout << j << " ";
        }
        cout << endl;
    }
}