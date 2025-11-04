#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Noeud {
public:
    int cle;
    string valeur;
    Noeud* suivant;
    Noeud(int c, string v) : cle(c), valeur(v), suivant(nullptr) {}
};

class TableHachage {
private:
    vector<Noeud*> table;
    int taille;

    int hachage(int cle) const {
        return cle % taille;
    }

public:
    TableHachage(int t = 10) : taille(t), table(t, nullptr) {}

    void inserer(int cle, string valeur) {
        int index = hachage(cle);
        Noeud* nouveau = new Noeud(cle, valeur);
        nouveau->suivant = table[index];
        table[index] = nouveau;
    }

    string rechercher(int cle) const {
        int index = hachage(cle);
        Noeud* courant = table[index];
        while (courant != nullptr) {
            if (courant->cle == cle) return courant->valeur;
            courant = courant->suivant;
        }
        return "";
    }

    void supprimer(int cle) {
        int index = hachage(cle);
        Noeud* courant = table[index];
        Noeud* precedent = nullptr;

        while (courant != nullptr && courant->cle != cle) {
            precedent = courant;
            courant = courant->suivant;
        }

        if (courant == nullptr) return;

        if (precedent == nullptr)
            table[index] = courant->suivant;
        else
            precedent->suivant = courant->suivant;

        delete courant;
    }

    void afficher() const {
        for (int i = 0; i < taille; i++) {
            cout << i << ": ";
            Noeud* courant = table[i];
            while (courant != nullptr) {
                cout << "(" << courant->cle << ", " << courant->valeur << ") -> ";
                courant = courant->suivant;
            }
            cout << "NULL" << endl;
        }
    }
};

int main() {
    TableHachage th(5);

    th.inserer(1, "A");
    th.inserer(6, "B");
    th.inserer(11, "C");
    th.inserer(3, "D");

    th.afficher();
    cout << th.rechercher(6) << endl;

    th.supprimer(6);
    th.afficher();

    return 0;
}
