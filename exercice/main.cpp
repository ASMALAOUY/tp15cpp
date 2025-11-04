#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;

template <typename T>
class Pile {
private:
    T* data;
    int capacite;
    int sommetIndex;

public:
    Pile(int cap = 10) : capacite(cap), sommetIndex(-1) {
        data = new T[capacite];
    }

    ~Pile() {
        delete[] data;
    }

    bool estVide() const {
        return sommetIndex == -1;
    }

    void empiler(T element) {
        if (sommetIndex + 1 == capacite) return;
        data[++sommetIndex] = element;
    }

    T depiler() {
        if (estVide()) throw runtime_error("pile vide");
        return data[sommetIndex--];
    }

    T sommet() const {
        if (estVide()) throw runtime_error("pile vide");
        return data[sommetIndex];
    }

    void inverser() {
        int i = 0, j = sommetIndex;
        while (i < j) {
            T temp = data[i];
            data[i] = data[j];
            data[j] = temp;
            i++; j--;
        }
    }

    void afficher() const {
        for (int i = sommetIndex; i >= 0; i--)
            cout << data[i] << " ";
        cout << endl;
    }
};

int main() {
    Pile<int> p1;
    p1.empiler(1);
    p1.empiler(2);
    p1.empiler(3);
    p1.afficher();
    p1.inverser();
    p1.afficher();

    Pile<string> p2;
    p2.empiler("A");
    p2.empiler("B");
    p2.empiler("C");
    p2.afficher();
    cout << p2.sommet() << endl;
    p2.depiler();
    p2.afficher();

    Pile<double> p3;
    p3.empiler(1.5);
    p3.empiler(2.7);
    p3.afficher();

    return 0;
}
