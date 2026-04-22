// 18. Se dau 10 loturi de pamint (soci) si 10 luni de nastere a proprietarului.
// Sa se elaboreze un program care citeste, afiseaza si prelucreaza datele
// despre loturi de pamint folosind fisiere binare:
// - Creare/Afisare/Adaugare/Modificare a fisierului binar
// - Sortare dupa arie si dupa nume
// - Calcularea valorii medii a ariei
// - Listarea loturilor dupa diferite criterii (aria > medie, luna nastere, min/max)
// Tema: Loturi de pamint. Varianta 18. Elaborat de Terentii Iulian.

#include <iostream>
#include "actual.cpp"
#include "service.cpp"
using namespace std;

int main()
{
    system("color F0");
    int key;
    do {
        cout << "\n=== Loturi de pamint (Varianta 18) ===" << endl;
        cout << "1. Creare fisier binar din lista txt" << endl;
        cout << "2. Afisare toate loturile in tabel" << endl;
        cout << "3. Adaugare loturi noi din fisier" << endl;
        cout << "4. Modificare aria unui lot dupa ID" << endl;
        cout << "5. Sortare dupa arie crescator" << endl;
        cout << "6. Sortare dupa nume alfabetic" << endl;
        cout << "7. Calcul valoarea medie a ariei" << endl;
        cout << "8. Lista loturi cu aria peste medie" << endl;
        cout << "9. Filtrare dupa luna de nastere" << endl;
        cout << "10. Gaseste lotul cu aria maxima" << endl;
        cout << "11. Gaseste lotul cu aria minima" << endl;
        cout << "12. Numar total si aria totala" << endl;
        cout << "0. Iesire din program" << endl;
        cout << "Alegeti optiunea: ";
        cin >> key;
        switch(key) {
            case 1: Creare(); break;
            case 2: Afisare(); break;
            case 3: Adaugare(); break;
            case 4: Modificare(); break;
            case 5: SortAria(); break;
            case 6: SortNume(); break;
            case 7: ValoareMedie(); break;
            case 8: Lista1(); break;
            case 9: Lista2(); break;
            case 10: Lista3(); break;
            case 11: Lista4(); break;
            case 12: Lista5(); break;
        }

    }while(key);

    return 0;
}
