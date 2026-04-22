#include <iostream>
#include <iomanip>
#include <conio.h>
#include <cmath>
using namespace std;

// Verificare daca un numar este prim
int EstePrim(int n) {
    if (n < 2) return 0;
    if (n == 2) return 1;
    if (n % 2 == 0) return 0;
    for (int i = 3; i <= (int)sqrt(n); i += 2)
        if (n % i == 0) return 0;
    return 1;
}

// Numarul de cifre ale unui numar
int NrCifre(int n) {
    if (n == 0) return 1;
    int c = 0;
    while (n > 0) { c++; n /= 10; }
    return c;
}

// Verificare daca un numar este n-briliant
// Un numar n-briliant = produsul a doua numere prime, fiecare avand exact n cifre
int EsteBriliant(int numar, int n) {
    int limInf = 1, limSup = 1;
    for (int i = 0; i < n - 1; i++) limInf *= 10;  // 10^(n-1)
    for (int i = 0; i < n; i++) limSup *= 10;       // 10^n
    limSup--;  // cel mai mare numar cu n cifre

    for (int i = limInf; i <= limSup; i++) {
        if (EstePrim(i) && numar % i == 0) {
            int j = numar / i;
            if (j >= limInf && j <= limSup && EstePrim(j))
                return 1;
        }
        if (i > numar) break;
    }
    return 0;
}

// Afisare primele k numere n-briliante
void AfisareBriliante(int n, int k) {
    int limInf = 1, limSup = 1;
    for (int i = 0; i < n - 1; i++) limInf *= 10;
    for (int i = 0; i < n; i++) limSup *= 10;
    limSup--;

    int count = 0;
    cout << "\nPrimele " << k << " numere " << n << "-briliante:" << endl;
    for (int p1 = limInf; p1 <= limSup && count < k; p1++) {
        if (!EstePrim(p1)) continue;
        for (int p2 = p1; p2 <= limSup && count < k; p2++) {
            if (!EstePrim(p2)) continue;
            long long produs = (long long)p1 * p2;
            count++;
            cout << setw(4) << count << ". " << p1 << " x " << p2 << " = " << produs << endl;
        }
    }
    if (count == 0)
        cout << "Nu au fost gasite numere " << n << "-briliante." << endl;
}

// Gaseste cel mai mic numar n-briliant
long long MinBriliant(int n) {
    int limInf = 1;
    for (int i = 0; i < n - 1; i++) limInf *= 10;
    for (int p = limInf; ; p++) {
        if (EstePrim(p))
            return (long long)p * p;
    }
}

// Gaseste cel mai mare numar n-briliant
long long MaxBriliant(int n) {
    int limSup = 1;
    for (int i = 0; i < n; i++) limSup *= 10;
    limSup--;
    for (int p = limSup; p >= 2; p--) {
        if (EstePrim(p))
            return (long long)p * p;
    }
    return 0;
}

// Numara numerele n-briliante intr-un interval [a, b]
int NumaraBriliante(int n, long long a, long long b) {
    int limInf = 1, limSup = 1;
    for (int i = 0; i < n - 1; i++) limInf *= 10;
    for (int i = 0; i < n; i++) limSup *= 10;
    limSup--;

    int count = 0;
    for (int p1 = limInf; p1 <= limSup; p1++) {
        if (!EstePrim(p1)) continue;
        for (int p2 = p1; p2 <= limSup; p2++) {
            if (!EstePrim(p2)) continue;
            long long produs = (long long)p1 * p2;
            if (produs > b) break;
            if (produs >= a) count++;
        }
    }
    return count;
}

// Verifica un numar concret
void VerificaNumar(int n) {
    long long numar;
    cout << "Introduceti numarul de verificat: ";
    cin >> numar;

    int limInf = 1, limSup = 1;
    for (int i = 0; i < n - 1; i++) limInf *= 10;
    for (int i = 0; i < n; i++) limSup *= 10;
    limSup--;

    int gasit = 0;
    for (int p1 = limInf; p1 <= limSup; p1++) {
        if (!EstePrim(p1)) continue;
        if (numar % p1 == 0) {
            long long p2 = numar / p1;
            if (p2 >= p1 && p2 <= limSup && EstePrim((int)p2)) {
                cout << numar << " ESTE " << n << "-briliant: " << p1 << " x " << p2 << endl;
                gasit = 1;
                break;
            }
        }
    }
    if (!gasit)
        cout << numar << " NU ESTE " << n << "-briliant." << endl;
}

// Afisare numere prime cu n cifre
void AfisarePrime(int n) {
    int limInf = 1, limSup = 1;
    for (int i = 0; i < n - 1; i++) limInf *= 10;
    for (int i = 0; i < n; i++) limSup *= 10;
    limSup--;

    int count = 0;
    cout << "\nNumerele prime cu " << n << " cifre:" << endl;
    for (int i = limInf; i <= limSup; i++) {
        if (EstePrim(i)) {
            cout << setw(8) << i;
            count++;
            if (count % 10 == 0) cout << endl;
        }
    }
    cout << "\nTotal numere prime cu " << n << " cifre: " << count << endl;
}

int main()
{
    system("color F0");
    int optiune, n, k;

    cout << "Proiect nr. 3, elaborat de Terentii Iulian!" << endl;
    cout << "Tema: Numerele n-briliante" << endl;
    cout << "\nCe este un numar n-briliant?" << endl;
    cout << "Un numar n-briliant = produsul a doua numere prime," << endl;
    cout << "fiecare avand exact n cifre." << endl;
    cout << "Exemplu: 1-briliant: 2x3=6, 3x7=21, 7x7=49" << endl;
    cout << "         2-briliant: 11x11=121, 11x13=143\n" << endl;

    cout << "Introduceti n (numarul de cifre): ";
    cin >> n;

    do {
        cout << "\n=== Numerele " << n << "-briliante ===" << endl;
        cout << "1. Afisare primele k numere n-briliante" << endl;
        cout << "2. Verificare numar" << endl;
        cout << "3. Cel mai mic/mare numar n-briliant" << endl;
        cout << "4. Numara n-briliante in interval [a,b]" << endl;
        cout << "5. Afisare numere prime cu n cifre" << endl;
        cout << "6. Schimba n" << endl;
        cout << "0. Iesire" << endl;
        cout << "Alegeti optiunea: ";
        cin >> optiune;

        switch (optiune) {
        case 1:
            cout << "Cate numere n-briliante? ";
            cin >> k;
            AfisareBriliante(n, k);
            break;
        case 2:
            VerificaNumar(n);
            break;
        case 3:
            cout << "\nCel mai mic numar " << n << "-briliant: " << MinBriliant(n) << endl;
            cout << "Cel mai mare numar " << n << "-briliant: " << MaxBriliant(n) << endl;
            break;
        case 4: {
            long long a, b;
            cout << "Introduceti limita inferioara: ";
            cin >> a;
            cout << "Introduceti limita superioara: ";
            cin >> b;
            cout << "In intervalul [" << a << ", " << b << "] sunt "
                 << NumaraBriliante(n, a, b) << " numere " << n << "-briliante." << endl;
            break;
        }
        case 5:
            AfisarePrime(n);
            break;
        case 6:
            cout << "Introduceti noul n: ";
            cin >> n;
            break;
        case 0:
            cout << "Programul se inchide..." << endl;
            break;
        default:
            cout << "Optiune invalida!" << endl;
        }
        if (optiune != 0) getch();
    } while (optiune);

    return 0;
}
