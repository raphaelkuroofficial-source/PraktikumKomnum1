#include <bits/stdc++.h>
#include "exprtk.hpp"
using namespace std;

int main(){
    double x;

    exprtk::symbol_table<double> symbol;
    symbol.add_variable("x", x);
    symbol.add_constants();

    exprtk::expression<double> expres;
    expres.register_symbol_table(symbol);

    exprtk::parser<double> parser;

    cout << "Masukkan fungsi f(x) : ";
    string str;
    getline(cin, str);
    parser.compile(str, expres);

    auto f = [&](double val) {
        x = val;
        return expres.value();
    };

    double batasKiri, batasKanan, interval;
    int jumlahPias;

    cout << "\nMasukkan nilai batas kiri :";
    cin >> batasKiri;
    cout << "Masukkan nilai batas kanan :";
    cin >> batasKanan;
    cout << "Masukkan jumlah pias :";
    cin >> jumlahPias; 

    double sumLuas = 0;


    //trapeziodal
    for(int i = 0; i < jumlahPias; i++){
        interval = (batasKanan - batasKiri) / jumlahPias;
        double x1 = batasKiri + i * interval;
        double x2 = batasKiri + (i + 1) * interval;

        double y1 = f(x1);
        double y2 = f(x2);

        double luasPias = (y1 + y2) * interval / 2.0;
        sumLuas += luasPias;
    }


    cout << "Hasil integrasi trapezoidal: " << sumLuas << endl;

    cout << "\nMasukkan jumlah level untuk metode romberg: ";
    int level;
    cin >> level;

    vector<vector<double>> romberg(level, vector<double>(level, 0.0));

    // Romberg
    for(int i = 0; i < level; i++){
        int n = pow(2, i);
        double h = (batasKanan - batasKiri) / n;

        double sum = 0;

        //trapezoidal[n]
        for(int j = 0; j < n; j++){
            double x1 = batasKiri + j * h;
            double x2 = batasKiri + (j + 1) * h;

            sum += f(x1) + f(x2);
        }
        romberg[i][0] = (h / 2.0) * sum;

        for(int k = 1; k <= i; k++){
            romberg[i][k] = (pow(4, k) * romberg[i][k - 1] - romberg[i - 1][k - 1]) / (pow(4, k) - 1);
        }
    }

    cout << "Hasil integrasi Romberg: " << romberg[level - 1][level - 1] << endl;

    cout << "\nPerbandingan antara Romberg dan Trapezoidal sebagai Romberg dengan ground truth: " << 100 - abs(romberg[level - 1][level - 1] - sumLuas) / romberg[level - 1][level - 1] * 100 << "%" << endl;
}