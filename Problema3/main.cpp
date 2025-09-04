#include <iostream>
#include <vector>
#include <memory>
#include <string>

using namespace std;

class Vehicul {
protected:
    int viteza_maxima;
public:
    Vehicul(int viteza) : viteza_maxima(viteza) {}
    virtual ~Vehicul() = default;

    virtual void accelereaza() = 0;
    virtual void afiseazaTip() {
        cout << "Vehicul generic, viteza maxima: " << viteza_maxima << endl;
    }
};

class Masina : public Vehicul {
    int nr_usi;
public:
    Masina(int viteza, int usi) : Vehicul(viteza), nr_usi(usi) {}

    void accelereaza() override {
        cout << "Masina accelereaza... (viteza maxima: " << viteza_maxima << ", usi: " << nr_usi << ")" << endl;
    }

    void afiseazaTip() override {
        cout << "Tip: Masina, nr usi: " << nr_usi << ", viteza maxima: " << viteza_maxima << endl;
    }
};

class Motocicleta : public Vehicul {
    bool are_sidecar;
public:
    Motocicleta(int viteza, bool sidecar) : Vehicul(viteza), are_sidecar(sidecar) {}

    void accelereaza() override {
        cout << "Motocicleta accelereaza rapid... (viteza maxima: " << viteza_maxima
             << (are_sidecar ? ", cu sidecar)" : ", fara sidecar)") << endl;
    }

    void afiseazaTip() override {
        cout << "Tip: Motocicleta, " << (are_sidecar ? "cu sidecar" : "fara sidecar")
             << ", viteza maxima: " << viteza_maxima << endl;
    }
};

template <typename T>
void gestioneazaVehicule(const vector<T*>& vehicule) {
    for (const auto& vehicul : vehicule) {
        vehicul->afiseazaTip();
        vehicul->accelereaza();
        cout << "------------------------" << endl;
    }
}

int main() {
    vector<Vehicul*> vehicule;

    vehicule.push_back(new Masina(180, 4));
    vehicule.push_back(new Motocicleta(200, false));
    vehicule.push_back(new Masina(150, 2));
    vehicule.push_back(new Motocicleta(170, true));

    gestioneazaVehicule(vehicule);

    for (auto v : vehicule) {
        delete v;
    }

    return 0;
}
