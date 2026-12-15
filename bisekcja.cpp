#include <iostream>
#include <vector>
#include <cmath>
#include "sturm.h"
#include "bisekcja.h"

double bisekcja(const std::vector<double>& wielomian, double a, double b, double tolerancja){
    double c = a + (b - a) / 2.0;

    while ((b - a) / 2 > tolerancja){
        c = a + (b - a) / 2.0;
        double fc = schemat_hornera(wielomian, c);
        double fa = schemat_hornera(wielomian, a);
        if(fc == 0) return c;
        if((fa * fc) < 0) b = c;
        else a = c;
    }
    return c;
}

void izoluj(const std::vector<std::vector<double>>& ciag, double a, double b, std::vector<Przedzial>& wynik, double min_szer) {
    // izoluje pierwiastki na osobne przedialy
    int n = ile_pierwiastkow(ciag, a, b);

    if (n == 0) {
        return;
    }

    if (n == 1 || b - a < min_szer) {
        Przedzial p;
        p.a = a;
        p.b = b;
        wynik.push_back(p);
        return;
    }

    double c = a + (b - a) / 2.0;
    izoluj(ciag, a, c, wynik, min_szer); //lewa polowka (a, c]
    izoluj(ciag, c, b, wynik, min_szer); //prawa polowka (c, b]
}

std::vector<double> usun_potegi(const std::vector<double>& wielomian, const std::vector<double>& nwd){
    // nwd - ostatni element ciagu Sturma
    if(stopien_wiel(nwd) == 0) return wielomian;

    std::vector<double> iloraz, reszta;
    metoda_dzielenia(wielomian, nwd, iloraz, reszta);
    return iloraz;
}