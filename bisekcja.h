# pragma once 
#include <vector>

//jeden kawalek osi (a, b], w ktorym jest dokladnie jeden pierwiastek
struct Przedzial {
    double a;
    double b;
};

double bisekcja(const std::vector<double>& wielomian, double a, double b, double tolerancja);
void izoluj(const std::vector<std::vector<double>>& ciag, double a, double b, std::vector<Przedzial>& wynik, double min_szer = 1e-10);
std::vector<double> usun_potegi(const std::vector<double>& wielomian, const std::vector<double>& nwd);