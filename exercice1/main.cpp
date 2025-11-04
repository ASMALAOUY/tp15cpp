#include <iostream>
using namespace std;

class Noeud {
public:
    int valeur;
    Noeud* suivant;

    Noeud(int v) : valeur(v), suivant(nullptr) {}
};

class ListeChainee {
private:
    Noeud* tete;
    int nbElements;

public:

    ListeChainee() : tete(nullptr), nbElements(0) {}

    ~ListeChainee() {
        Noeud* courant = tete;
        while (courant != nullptr) {
            Noeud* temp = courant;
            courant = courant->suivant;
            delete temp;
        }
    }


    void ajouterDebut(int valeur) {
        Noeud* nouveau = new Noeud(valeur);
        nouveau->suivant = tete;
        tete = nouveau;
        nbElements++;
    }


    void ajouterFin(int valeur) {
        Noeud* nouveau = new Noeud(valeur);
        if (tete == nullptr) {
            tete = nouveau;
        } else {
            Noeud* courant = tete;
            while (courant->suivant != nullptr)
                courant = courant->suivant;
            courant->suivant = nouveau;
        }
        nbElements++;
    }


    void supprimer(int valeur) {
        if (tete == nullptr) return;

        if (tete->valeur == valeur) {
            Noeud* temp = tete;
            tete = tete->suivant;
            delete temp;
            nbElements--;
            return;
        }

        Noeud* courant = tete;
        while (courant->suivant != nullptr && courant->suivant->valeur != valeur)
            courant = courant->suivant;

        if (courant->suivant != nullptr) {
            Noeud* temp = courant->suivant;
            courant->suivant = temp->suivant;
            delete temp;
            nbElements--;
        }
    }


    void afficher() const {
        Noeud* courant = tete;
        while (courant != nullptr) {
            cout << courant->valeur << " -> ";
            courant = courant->suivant;
        }
        cout << "NULL" << endl;
    }


    int taille() const {
        return nbElements;
    }


    class Iterator {
    private:
        Noeud* courant;
    public:
        Iterator(Noeud* n) : courant(n) {}
        int operator*() const { return courant->valeur; }
        Iterator& operator++() { courant = courant->suivant; return *this; }
        bool operator!=(const Iterator& other) const { return courant != other.courant; }
    };

    Iterator begin() const { return Iterator(tete); }
    Iterator end() const { return Iterator(nullptr); }
};

int main() {
    ListeChainee list;

    list.ajouterDebut(3);
    list.ajouterDebut(1);
    list.ajouterFin(5);
    list.ajouterFin(7);

    cout << "Liste : ";
    list.afficher();

    cout << "Taille : " << list.taille() << endl;

    list.supprimer(5);

    cout << "Apres suppression : ";
    list.afficher();

    cout << "Parcours avec iterateur : ";
    for (int v : list) {
        cout << v << " ";
    }
    cout << endl;

    return 0;
}
