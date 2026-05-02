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

    double kiri, kanan, tengah;
    cout << "\nMasukkan nilai kiri :";
    cin >> kiri;
    cout << "Masukkan nilai kanan :"; 
    cin >> kanan;

    auto f = [&](double val) {
        x = val;
        return expres.value();
    };

    if(f(kiri) * f(kanan) > 0){
        cout << "Cari Kiri Dan Kanan Yang Lain" << endl;
        cout << "f(kiri): " << f(kiri) << ", f(kanan): " << f(kanan) << endl;
    }else{
        cout << "\nmau berapa banyak iterasi? ";
        int iterasi;
        cin >> iterasi;
        if(kiri > kanan){
            swap(kiri, kanan);
        }

        tengah = kanan - ((f(kanan)*(kiri - kanan)) / (f(kiri) - f(kanan)));
        for(int i = 0; i < iterasi; i++){
            if(f(tengah) == 0){
                cout << "Akar ditemukan: " << tengah << endl;
                return 0;
            }else if(f(kiri) * f(tengah) < 0){
                kanan = tengah;
            }else{
                kiri = tengah;
            }
            tengah = kanan - ((f(kanan)*(kiri - kanan)) / (f(kiri) - f(kanan)));

            double fkiri = f(kiri);
            double fkanan = f(kanan);
            double ftengah = f(tengah);

            cout << "Iterasi " << i + 1 << ": ";
            cout << "f(" << kiri << "): " << fkiri
                << ", f(" << kanan << "): " << fkanan
                << ", f(" << tengah << "): " << ftengah << endl;
        }
    cout << "\nAkar mendekati: " << tengah << endl;
    }

    FILE* gp = popen("gnuplot -persistent", "w");

    fprintf(gp, "set title 'Grafik Fungsi'\n");
    fprintf(gp, "plot '-' with lines title 'f(x)', '-' with points pt 7 ps 2 title 'akar'\n");

    // kurva
    for (double i = kiri - 5; i <= kanan + 5; i += 0.1) {
        fprintf(gp, "%lf %lf\n", i, f(i));
    }
    fprintf(gp, "e\n");

    // titik akar
    fprintf(gp, "%lf %lf\n", tengah, f(tengah));
    fprintf(gp, "e\n");

    pclose(gp);

    cout << "Press Enter to exit...";
    cin.ignore();
    cin.get();

    return 0;
}
