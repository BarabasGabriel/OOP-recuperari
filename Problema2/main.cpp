#include <iostream>
#include <vector>
#include <memory>
#include <string>

using namespace std;

class Comanda {
protected:
    int id_comanda;
    double valoare_totala;
public:
    Comanda(int id, double valoare) : id_comanda(id), valoare_totala(valoare) {}
    virtual ~Comanda() = default;

    virtual void proceseaza() = 0;
    virtual void afiseazaDetalii() {
        cout << "ID Comanda: " << id_comanda << ", Valoare totala: " << valoare_totala << endl;
    }
};

class ComandaOnline : public Comanda {
    string adresa_livrare;
public:
    ComandaOnline(int id, double valoare, const string& adresa)
        : Comanda(id, valoare), adresa_livrare(adresa) {}

    void proceseaza() override {
        cout << "Comanda online #" << id_comanda << ": Livrare initiata la adresa " << adresa_livrare << endl;
    }

    void afiseazaDetalii() override {
        Comanda::afiseazaDetalii();
        cout << "Adresa livrare: " << adresa_livrare << endl;
    }
};

class ComandaMagazin : public Comanda {
    int nr_casier;
public:
    ComandaMagazin(int id, double valoare, int casier)
        : Comanda(id, valoare), nr_casier(casier) {}

    void proceseaza() override {
        cout << "Comanda magazin #" << id_comanda << ": Tranzactie finalizata la casierul " << nr_casier << endl;
    }

    void afiseazaDetalii() override {
        Comanda::afiseazaDetalii();
        cout << "Numar casier: " << nr_casier << endl;
    }
};

template <typename T>
class ProcesorComenzi {
    vector<shared_ptr<T>> comenzi;
public:
    void adaugaComanda(shared_ptr<T> comanda) {
        comenzi.push_back(comanda);
    }

    void ruleazaProcesare() {
        for (auto& comanda : comenzi) {
            comanda->afiseazaDetalii();
            comanda->proceseaza();
            cout << "------------------------" << endl;
        }
    }
};

int main() {
    ProcesorComenzi<Comanda> procesor;

    auto c1 = make_shared<ComandaOnline>(1, 250.5, "Str. Libertatii nr. 10");
    auto c2 = make_shared<ComandaMagazin>(2, 120.0, 3);
    auto c3 = make_shared<ComandaOnline>(3, 99.99, "Bd. Unirii nr. 5");

    procesor.adaugaComanda(c1);
    procesor.adaugaComanda(c2);
    procesor.adaugaComanda(c3);

    procesor.ruleazaProcesare();

    return 0;
}
