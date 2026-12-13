#include <iostream>
#include <vector>
#include <string>
#include "sturm.h"
using namespace std;

//wywoluje pojedynczy test
bool testy(const vector<double>& wielomian, double a, double b, int pierwiastki, const string& nazwa_testu) {
	int wynik_testu = ile_pierwiastkow(metoda_sturma(wielomian), a, b);
	bool ok = (pierwiastki == wynik_testu);
	cout << (ok ? "[OK]    " : "[BLAD]  ") << nazwa_testu
		<< " | oczekiwano: " << pierwiastki
		<< ", wynik Sturma: " << wynik_testu << endl;
	return ok;
}

int przeprowadz_testy() {
	int ok = 0, razem = 0;
	auto t = [&](const vector<double>& w, double a, double b, int p, const string& n) {
		razem++;
		if (testy(w, a, b, p, n)) ok++;
		};


	t({ 5, 2 }, -3, 0, 1, "2x + 5 (pierwiastek -2.5)");
	t({ 5, 2 }, -2, 0, 0, "2x + 5 poza przedzialem");
	t({ 6, -5, 1 }, 0, 10, 2, "x^2 - 5x + 6 (pierwiastki 2 i 3)");
	t({ 5, 2, 1 }, -100, 100, 0, "x^2 + 2x + 5 (brak pierwiastkow rzeczywistych)");

	t({ 4, 0, -1 }, -5, 5, 2, "-x^2 + 4 na (-5,5]");
	t({ 4, 0, -1 }, 0, 5, 1, "-x^2 + 4 na (0,5]");
	t({ 0, -4, -2, 2 }, -2, 3, 3, "2x(x-2)(x+1) na (-2,3]");

	t({ 2, -3, 0, 1 }, -3, 3, 2, "(x-1)^2 (x+2): pierwiastki 1 (podwojny) i -2");
	t({ 0, 0, 0, 0, 1 }, -1, 1, 1, "x^4 (pierwiastek poczworny)");
	t({ 1, 2, 1 }, -2, 0, 1, "(x+1)^2");

	t({ 6, -7, 0, 1 }, -4, 3, 3, "(x+3)(x-1)(x-2) na (-4,3]");
	t({ 6, -7, 0, 1 }, -4, 0, 1, "(x+3)(x-1)(x-2) na (-4,0]");
	t({ 6, -7, 0, 1 }, 0, 1.5, 1, "(x+3)(x-1)(x-2) na (0,1.5]");

	t({ 6, -5, 1 }, 2, 3, 1, "x^2 - 5x + 6 na (2,3]: a nie liczy sie, b liczy sie");
	t({ 0, -4, -2, 2 }, -1, 0, 1, "2x(x-2)(x+1) na (-1,0]");
	t({ -1, 0, 1 }, -5, 1, 2, "x^2 - 1 na (-5,1]: b = pierwiastek liczy sie");

	t({ -1, 0, 0, 0, 0, 0, 1 }, -2, 2, 2, "x^6 - 1 (tylko +1 i -1 rzeczywiste)");
	t({ -1, 0, 0, 0, 0, 0, 1 }, 0, 2, 1, "x^6 - 1 na (0,2]");
	t({ 720, -1764, 1624, -735, 175, -21, 1 }, 0, 7, 6, "(x-1)...(x-6) stopnia 6");
	t({ 720, -1764, 1624, -735, 175, -21, 1 }, 2.5, 4.5, 2, "(x-1)...(x-6) na (2.5,4.5]");

	t({ 2000, -3000, 1000 }, 0, 3, 2, "1000(x-1)(x-2)");
	t({ 2e-9, -3e-9, 1e-9 }, 0, 3, 2, "1e-9 (x-1)(x-2)");

	cout << endl << "Zaliczono " << ok << "/" << razem << " testow" << endl;
	return ok == razem ? 0 : 1;
}