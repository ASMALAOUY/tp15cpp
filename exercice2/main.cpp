#include <iostream>
#include <stdexcept>
using namespace std;

class Noeud {
public:
    int valeur;
    Noeud* suivant;

    Noeud(int v) : valeur(v), suivant(nullptr) {}
};

class File {
private:
    Noeud* debut;
    Noeud* fin;
    int nbElements;
    int capaciteMax;

public:
    File(int capacite = 10) : debut(nullptr), fin(nullptr), nbElements(0), capaciteMax(capacite) {}

    ~File() {
        while (!estVide()) defiler();
    }

    bool estVide() const {
        return nbElements == 0;
    }

    bool estPleine() const {
        return nbElements == capaciteMax;
    }


    void enfiler(int valeur) {
        if (estPleine()) {
            cout << "Erreur : La file est pleine !" << endl;
            return;
        }
        Noeud* nouveau = new Noeud(valeur);
        if (estVide())
            debut = fin = nouveau;
        else {
            fin->suivant = nouveau;
            fin = nouveau;
        }
        nbElements++;
    }


    int defiler() {
        if (estVide())
            throw runtime_error("Erreur : Tentative de defilement sur une file vide !");

        Noeud* temp = debut;
        int valeur = temp->valeur;
        debut = debut->suivant;
        delete temp;
        nbElements--;

        if (estVide()) fin = nullptr;

        return valeur;
    }

    void afficher() const {
        Noeud* courant = debut;
        cout << "File : ";
        while (courant != nullptr) {
            cout << courant->valeur << " -> ";
            courant = courant->suivant;
        }
        cout << "NULL" << endl;
        cout << "(Elements : " << nbElements << "/" << capaciteMax << ")" << endl;
    }
};

int main() {
    File f(5);
    int choix, valeur;

    do {
        cout << "\n---- Menu File d'attente ----\n";
        cout << "1. Enfiler (ajouter)\n";
        cout << "2. Defiler (retirer)\n";
        cout << "3. Afficher la file\n";
        cout << "4. Quitter\n";
        cout << "Votre choix : ";
        cin >> choix;

        switch (choix) {
        case 1:
            cout << "Entrer une valeur : ";
            cin >> valeur;
            f.enfiler(valeur);
            break;

        case 2:
            try {
                valeur = f.defiler();
                cout << "Element defile : " << valeur << endl;
            }
            catch (const exception& e) {
                cout << e.what() << endl;
            }
            break;

        case 3:
            f.afficher();
            break;

        case 4:
            cout << "Au revoir !" << endl;
            break;

        default:
            cout << "Choix invalide !" << endl;
        }

    } while (choix != 4);

    return 0;
}
