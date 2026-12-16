#include <iostream>
#include <vector>
#include <cstring>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include "sturm.h"
#include "test.h"
#include "bisekcja.h"

using namespace std;


void metoda_wczytania_wiel(vector<double>& wielomian, double& a, double& b) {
	//Funkcja zwraca stopien wielomianu
	//wielomian[out] - wektor ze wspolczynnikami wielomianu
	//a - lewy koniec przedzialu,  b - prawy koniec przedzialu

	int stopien_wielomianu = 0;
	//petla sprawdzajaca poprawnosc podanego stopnia
	while (stopien_wielomianu < 1) {
		cout << "Podaj stopien wielomianu (liczba calkowita >= 1): ";
		if (!(cin >> stopien_wielomianu) || stopien_wielomianu < 1) {
			cout << "Podales nieprawidlowa wartosc." << endl;
			cin.clear();
			cin.ignore(1000, '\n');
			stopien_wielomianu = 0;
		}
	}

	wielomian.assign(stopien_wielomianu + 1, 0.0); //wypelnij wektor 0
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

	//wczytanie przedzialu [a,b]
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
// argc - liczba argumentow z wiersza polecen, argv - tab wsk na napisy = arg wiersza polecen  
	if (argc > 1 && strcmp(argv[1], "test") == 0) { //czy wpisano min 1 arg
		return przeprowadz_testy();
	}

	cout << setprecision(12);
	//wczytanie stopnnia, wsp i krancow przedzialu [a,b]
	vector<double> wielomian;
	double a, b;
	metoda_wczytania_wiel(wielomian, a, b);

	vector<vector<double>> ciag = metoda_sturma(wielomian);
	cout << "Liczba wielomianow w ciagu Sturma: " << ciag.size() << endl;
	cout << "Liczba pierwiastkow w (" << a << ", " << b << "]: " << ile_pierwiastkow(ciag, a, b) << endl;

	// izolowanie przedzialow, kazdy ma tylko 1 pierwiastek
	vector<Przedzial> przedzialy; // wyizolowane przedzialy
	izoluj(ciag, a, b, przedzialy);

	// usuniecie poteg z wielomianu (nie zmienia to miejsc zerowych)
	vector<double> pojedynczy_wielomian = usun_potegi(wielomian, ciag[ciag.size()-1]);

	// obliczenie wszystkich pierwiastkow
	vector<double> pierwiastki;
	for(size_t i = 0; i < przedzialy.size(); ++i){
		double x = bisekcja(pojedynczy_wielomian, przedzialy[i].a, przedzialy[i].b, 1e-10);
		pierwiastki.push_back(x);
		cout << "Pierwiastek " << i + 1 << ": " << x << endl;
	}


	//sprawdzenie poprawnosci znalezionych pierwiastkow
	bool zgodne = true;

	//czy liczba znalezionych pierwiastkow zgadza sie ze sturmem
	if ((int)pierwiastki.size() != ile_pierwiastkow(ciag, a, b)) {
		zgodne = false;
		cout << "Liczba pierwiastkow nie zgadza sie ze Sturmem" << endl;
	}

	for (size_t i = 0; i < pierwiastki.size(); ++i){
		double x = pierwiastki[i];
		double lewy = (i == 0) ? a : (pierwiastki[i-1] + x) / 2;
		double prawy = (i + 1 == pierwiastki.size()) ? b : (x + pierwiastki[i+1]) / 2;
		if(ile_pierwiastkow(ciag, lewy, prawy) != 1){
			zgodne = false;
			cout << "Pierwiastek " << i + 1 << " (" << x << ") nie zgadza sie ze Sturmem" << endl;
		}

		// czy x jest naprawde pierwiastkiem (f musi zmienic znak obok x)
		double d = 1e-8 * max(1.0, fabs(x));
		double f_lewo = schemat_hornera(pojedynczy_wielomian, x - d);
		double f_prawo = schemat_hornera(pojedynczy_wielomian, x + d);
		if (f_lewo * f_prawo > 0) {
			zgodne = false;
			cout << "x = " << x << " nie jest pierwiastkiem (brak zmiany znaku)" << endl;
		}
	}

	if(zgodne) cout << "Liczba i polozenie pierwiastkow zgadzaja sie z ciagiem Sturma" << endl;

	return 0;
} 