#include <vector>
#include "sturm.h"
#include "bisekcja.h"

//szuka jedynego pierwiastka w przedziale (a, b] metoda bisekcji
//znak f(c) porownujemy z f(b), bo b nalezy do przedzialu, a a nie (f(a) moze byc 0)
double bisekcja(const std::vector<double>& wielomian, double a, double b, double tolerancja){
    double fb = schemat_hornera(wielomian, b);
    if (fb == 0) return b; //b jest pierwiastkiem
    double c = a + (b - a) / 2.0;

    while ((b - a) / 2 > tolerancja){
        c = a + (b - a) / 2.0;
        double fc = schemat_hornera(wielomian, c);
        fb = schemat_hornera(wielomian, b);
        if(fc == 0) return c;
        if((fb * fc) < 0) a = c; //zmiana znaku miedzy c i b -> pierwiastek w (c, b]
        else b = c;              //inaczej pierwiastek w (a, c]
    }
    return c;
}

//dzieli przedzial (a, b] na polowki, az w kazdym kawalku jest dokladnie jeden pierwiastek
//wynik - lista przedzialow do bisekcji
void izoluj(const std::vector<std::vector<double>>& ciag, double a, double b, std::vector<Przedzial>& wynik, double min_szer) {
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

//usuwa pierwiastki wielokrotne: dzieli wielomian przez NWD(w, w')
//wynik ma te same miejsca zerowe, ale kazde pojedyncze (f zmienia znak, wiec bisekcja dziala)
//nwd - ostatni element ciagu Sturma
std::vector<double> usun_potegi(const std::vector<double>& wielomian, const std::vector<double>& nwd){
    if(stopien_wiel(nwd) == 0) return wielomian; //brak pierwiastkow wielokrotnych

    std::vector<double> iloraz, reszta;
    metoda_dzielenia(wielomian, nwd, iloraz, reszta);
    return iloraz;
}