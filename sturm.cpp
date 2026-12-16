#include "sturm.h"
#include<cmath>
#include <algorithm>

using namespace std;

//zwraca stopien wielomianu
int stopien_wiel(const vector<double>& wielomian) {
	return (int)wielomian.size() - 1;
}

//wyznacza wsp pochodnej 
vector<double> pochodna(const vector<double>& wielomian) {
	int stopien = stopien_wiel(wielomian);
	if (stopien <= 0) {
		return { 0.0 };
	}

	vector<double> wynik_pochodnej;

	for (int i = 1; i <= stopien; ++i) {
		wynik_pochodnej.push_back(i * wielomian[i]);
	}
	return wynik_pochodnej;
}

//liczy wartosc wielomianu
double schemat_hornera(const vector<double>& wielomian, double x) {
	double wartosc_wielomianu = 0;
	for (int i = stopien_wiel(wielomian); i >= 0; i--) {
		wartosc_wielomianu = x * wartosc_wielomianu + wielomian[i]; //mnoze wynik przez x i dodaje kolejny wspolczynnik
	}
	return wartosc_wielomianu;
}

//dzieli wielomiany, z - iloraz, a - reszta z dzielenia
void metoda_dzielenia(const vector<double>& x, const vector<double>& y, vector<double>& z, vector<double>& a) {
	int stopien_x = stopien_wiel(x);
	int stopien_y = stopien_wiel(y);
	a = x; 
	if (stopien_y > stopien_x) {
		z.clear();
		return;
	}
	z.assign(stopien_x - stopien_y + 1, 0.0); // odejmowanie - stopien ilorazu
	for (int i = stopien_x - stopien_y; i >= 0; i--) {
		double b = a[i + stopien_y] / y[stopien_y];
		z[i] = b; //b - wspolczynnik ilorazu
		for (int j = 0; j <= stopien_y; j++) {
			a[i + j] -= b * y[j]; // -b*y przesuniete o i
		}
	}
	a.resize(stopien_y);
	double maks = 0;
	for (double c : x) maks = max(maks, fabs(c)); //po wszystkich elementach szuka max wsp dzielnej
	double eps = 1e-9 * maks;
	while (!a.empty() && fabs(a.back()) < eps) a.pop_back();
}

//liczy liczbe zmian znakow
int metoda_wprowadzania_przeciwnych_znakow(const vector<vector<double>>& ciag_sturma, double x) {
	int wprowadzone_zmiany = 0;
	int znak = 0; //ostatni niezerowy znak 1 - dod, -1 - ujemny, 0 - poczatkowy
	for (size_t i = 0; i < ciag_sturma.size(); ++i) {
		double wartosc_wiel_w_pkt = schemat_hornera(ciag_sturma[i], x);
		double maks = 0;
		for (double c : ciag_sturma[i]) {
			maks = max(maks, fabs(c));
		}
		if (fabs(wartosc_wiel_w_pkt) <= 1e-12*maks) {
			continue;
		}
		int znak_wartosci = (wartosc_wiel_w_pkt > 0) ? 1 : -1;
		if (znak != 0 && znak_wartosci != znak) {
			wprowadzone_zmiany++;
		}
		znak = znak_wartosci;
	}
	return wprowadzone_zmiany;
}

//liczba roznych pierwiastkow rzeczywistych wielomianu w przedziale
int ile_pierwiastkow(const vector<vector<double>>& ciag_sturma, double a, double b) {
	return metoda_wprowadzania_przeciwnych_znakow(ciag_sturma, a) - metoda_wprowadzania_przeciwnych_znakow(ciag_sturma, b);
}

vector<vector<double>> metoda_sturma(const vector<double>& wielomian) {
	vector<vector<double>> ciag_sturma;
	ciag_sturma.push_back(wielomian);
	ciag_sturma.push_back(pochodna(wielomian));
	while (stopien_wiel(ciag_sturma.back()) > 0) {
		vector<double> z;
		vector<double> a;
		metoda_dzielenia(ciag_sturma[ciag_sturma.size() - 2], ciag_sturma.back(), z, a);
		if (a.empty()) {
			break;
		}
		for (size_t i = 0; i < a.size(); ++i) {
			a[i] = -a[i];
		}
		ciag_sturma.push_back(a);
	
	}
	return ciag_sturma;
}
