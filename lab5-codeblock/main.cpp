#include <iostream>
void Creare();
void Afisare();
void Adaugare();
void Modificare();

void Sort1();
void Sort2();
void AddMedia();

void Lista1();
void Lista2();
void Lista3();
void Lista4();
void Lista5();
using namespace std;

int main()
{
    system("color F0");
    int key;
    do {
        cout << "1. Creare" << endl;
        cout << "2. Afisare" << endl;
        cout << "3. Adaugare" << endl;
        cout << "4. Modificare" << endl;
        cout << "5. Aranjare1" << endl;
        cout << "6. Aranjare2" << endl;
        cout << "7. Adaug ..." << endl;
        cout << "8. Lista1" << endl;
        cout << "9. Lista1" << endl;
        cout << "10. Lista1" << endl;
        cout << "11. Lista1" << endl;
        cout << "12. Lista1" << endl;
        cout << "0. Stop" << endl;
        cout << "Alege" << endl;
        cin >> key;
        switch(key) {
            case 1: Creare(); break;
            case 2: Afisare(); break;
            case 3: Adaugare(); break;
            case 4: Modificare(); break;
            case 5: Sort1(); break;
            case 6: Sort2(); break;
            case 7: AddMedia(); break;
            case 8: Lista1(); break;
        }

    }while(key);

    return 0;
}
