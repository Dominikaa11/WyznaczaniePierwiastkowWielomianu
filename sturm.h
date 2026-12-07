# pragma once
#include <vector>
using namespace std;

int stopien_wiel(const vector<double>& wielomian);
double schemat_hornera(const vector<double>& wielomian, double x);
vector<double> pochodna(const vector<double>& wielomian);
int metoda_wprowadzania_przeciwnych_znakow(const vector<vector<double>>& ciag_sturma, double x);
void metoda_dzielenia(const vector<double>& x, const vector<double>& y, vector<double>& z, vector<double>& a);
vector<vector<double>> metoda_sturma(const vector<double>& wielomian);
int ile_pierwiastkow(const vector<vector<double>>& ciag_sturma, double a, double b);

