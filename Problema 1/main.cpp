#include <iostream>
#include <vector>
#include <memory>
#include <string>

using namespace std;

class Angajat {
protected:
    string nume;
    double salariu_baza;
public:
    Angajat(const string& nume, double salariu_baza)
        : nume(nume), salariu_baza(salariu_baza) {}

    virtual ~Angajat() = default;

    virtual double calculeazaSalariu() const = 0;
    virtual void afiseazaDetalii() const = 0;
};

class AngajatFullTime : public Angajat {
    double bonus_anual;
public:
    AngajatFullTime(const string& nume, double salariu_baza, double bonus_anual)
        : Angajat(nume, salariu_baza), bonus_anual(bonus_anual) {}

    double calculeazaSalariu() const override {
        return salariu_baza + bonus_anual / 12.0;
    }

    void afiseazaDetalii() const override {
        cout << "Angajat Full Time: " << nume
             << ", Salariu baza: " << salariu_baza
             << ", Bonus anual: " << bonus_anual
             << ", Salariu total: " << calculeazaSalariu()
             << endl;
    }
};

class AngajatPartTime : public Angajat {
    int ore_lucrate;
    double tarif_ora;
public:
    AngajatPartTime(const string& nume, int ore_lucrate, double tarif_ora)
        : Angajat(nume, 0), ore_lucrate(ore_lucrate), tarif_ora(tarif_ora) {}

    double calculeazaSalariu() const override {
        return ore_lucrate * tarif_ora;
    }

    void afiseazaDetalii() const override {
        cout << "Angajat Part Time: " << nume
             << ", Ore lucrate: " << ore_lucrate
             << ", Tarif ora: " << tarif_ora
             << ", Salariu total: " << calculeazaSalariu()
             << endl;
    }
};

template <typename T>
void proceseazaAngajati(const vector<T*>& angajati) {
    for (const auto& angajat : angajati) {
        angajat->afiseazaDetalii();
    }
}

int main() {
    vector<Angajat*> angajati;

    angajati.push_back(new AngajatFullTime("Popescu Ana", 4000, 6000));
    angajati.push_back(new AngajatPartTime("Ionescu Mihai", 80, 30));
    angajati.push_back(new AngajatFullTime("Vasilescu Maria", 5000, 12000));
    angajati.push_back(new AngajatPartTime("Georgescu Vlad", 60, 25));

    proceseazaAngajati(angajati);

    for (auto angajat : angajati) {
        delete angajat;
    }

    return 0;
}
