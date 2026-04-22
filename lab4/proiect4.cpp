#include <iostream>
#include <iomanip>
#include <cstring>
#define DIM 121

using namespace std;

int NrCuvinte(char fraza[]);
int NrCuvinteIncepLitera(char fraza[], char lit);
int Cond1(char fraza[], char lit);
int Cond2(char fraza[], char lit);

int NrCuvinte(char fraza[]) {
    char copia[DIM], *cuvint;
    int n = 0;

    strcpy(copia, fraza);

    if ((cuvint = strtok(copia, " .,;:'\"\n")) == nullptr)
        return 0;

    cout << cuvint << " ";

    n++;

    while ((cuvint = strtok(nullptr, " .,;:'\"\n")) != nullptr) {
        cout << cuvint << " ";
        n++;
    }

    return n;
}

int NrCuvinteIncepLitera(char fraza[], char lit) {
    char copia[121], *cuvint;
    int n = 0;

    strcpy(copia, fraza);

    if ((cuvint = strtok(copia, " .,;:'\"\n")) == nullptr)
        return 0;

    if (cuvint[0] == lit) {
        cout << cuvint << " ";
        n++;
    }
    while ((cuvint = strtok(nullptr, " .,;:'\"\n")) != nullptr) {

        if (cuvint[0] == lit) {
            cout << cuvint << " ";
            n++;
        }
    }

    return n;
}

int main()
{
    char fraza[DIM] = "Astazi, 25.03.2026 la lectie sunt prezenti 10 studenti fara sef.";
    char lit;
    int optiune;

    do {
        cout << "Proiect nr. 4 Info text, elaborat de Terentii Iulian";
        cout << "\n1. Nr. de cuvinte dintr-o fraza";
        cout << "\n2. Cuvintele dintr-o fraza (cond. 1)";
        cout << "\n3. Cuvintele dintr-o fraza (cond. 2)";
        cout << "\n4. Nr. de cuvinte dintr-un fisier";
        cout << "\n5. Cuvintele dintr-un fisier (cond. 1)";
        cout << "\n6. Cuvintele dintr-un fisier (cond. 2)";
        cout << "\n7. De inscris in alt fisier cuvintele cond. 1/2";
        cout << "\n8. De sters dintr-un fisier cuvintele cond. 1/2";
        cout << "\n0. Stop\n";
        cin >> optiune;

        switch (optiune) {
        case 1:
            puts("Fraza initiala");
            puts(fraza);
            cout << "In fraza sunt " << NrCuvinte(fraza) << " cuvinte\n";
            break;
        case 2:
            puts("Fraza initiala");
            puts(fraza);
            cout << "Introduceti litera: ";
            cin >> lit;
            cout << "In fraza sunt " << NrCuvinteIncepLitera(fraza, lit) << " cuvinte care incep cu litera " << lit << "\n";
            break;
        case 3:
            break;
        case 4:
            break;
        case 5:
            break;
        case 6:
            break;
        case 7:
            break;
        case 8:
            break;
        case 0:
            cout << "Programul se inchide...";
            break;
        default:
            cout << "Optiune invalida! Incearca din nou.";
        }
        
    } while (optiune);

    return 0;
}