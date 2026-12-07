#include <iostream>
#include <vector>
#include <cstring>
#include "sturm.h"
#include "test.h"

using namespace std;
void metoda_wczytania_wiel(vector<double>& wielomian, double& a, double& b) {
	int stopien_wielomianu = 0;
	while (stopien_wielomianu < 1) {
		cout << "Podaj stopien wielomianu (liczba calkowita >= 1): ";
		if (!(cin >> stopien_wielomianu) || stopien_wielomianu < 1) {
			cout << "Podales nieprawidlowa wartosc." << endl;
			cin.clear();
			cin.ignore(1000, '\n');
			stopien_wielomianu = 0;
		}
	}

	wielomian.assign(stopien_wielomianu + 1, 0.0);
	cout << "Wspolczynniki wielomianu (od najwyzszej potegi):" << endl;
	for (int i = stopien_wielomianu; i >= 0; i--) {
		cout << "a" << i << " = ";
		while (!(cin >> wielomian[i]) || (i == stopien_wielomianu && wielomian[i] == 0)) {
			cin.clear();
			cin.ignore(1000, '\n');
			cout << "Nieprawidlowa wartosc";
			if (i == stopien_wielomianu) cout << " (a" << i << " nie moze byc zerem)";
			cout << "." << endl;
			cout << "a" << i << " = ";
		}
	}

	while (true) {
		cout << "Wprowadz przedzial (a b, gdzie a < b): ";
		if (cin >> a >> b && a < b) {
			break;
		}
		cin.clear();
		cin.ignore(1000, '\n');
		cout << "Wprowadziles nieprawidlowy przedzial." << endl;
	}
}


int main(int argc, char** argv) {
	if (argc > 1 && strcmp(argv[1], "test") == 0) {
		return przeprowadz_testy();
	}

	vector<double> wielomian;
	double a, b;
	metoda_wczytania_wiel(wielomian, a, b);

	vector<vector<double>> ciag = metoda_sturma(wielomian);
	cout << "Liczba wielomianow w ciagu Sturma: " << ciag.size() << endl;
	cout << "Liczba pierwiastkow w (" << a << ", " << b << "]: " << ile_pierwiastkow(ciag, a, b) << endl;
	return 0;
} 