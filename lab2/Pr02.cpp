#include <iostream>
#include <iomanip>
#include <conio.h>
#define DIM 100
#define MAX 500
// interfata programului
int Ready(int n, int a[]);                                                               // la intrare> n - nr. de elem.; la iesire> a - tabloul; F-a return 1/0 Ok
void PreView(int n, int a[], char[]);                                                    // la intrare> n - nr. de elem.; a - tabloul;
int Minim(int n, int a[]);                                                               // la intrare> n - nr. de elem.; a - tabloul; F-a return min
int Maxim(int n, int a[]);                                                               // la intrare> n - nr. de elem.; a - tabloul; F-a return max
float Media(int n, int a[]);                                                             // la intrare> n - nr. de elem.; a - tabloul; F-a return media
int Arrange(int n, int a[]);                                                             // la intrare> n - nr. de elem.; a - tabloul; F-a return 1/0 Ok
int Rotate(int n, int a[]);                                                              // la intrare> n - nr. de elem.; a - tabloul; F-a return tabloul schimbat (rot. la dreapta)
int Find(int n, int a[], int k);                                                         // la intrare> n - nr. de elem.; a - tabloul, k - elementul cautat; F-a return pozitia / n
int Insert(int &n, int a[], int k);                                                      // la intrare> n - nr. de elem.; a - tabloul, k - elementul adaugat;
                                                                                         // la iesire> n - nr. de elem.; a - tablou; F-a return 1/0 Ok
int Remove(int &n, int a[], int k);                                                      // la intrare> n - nr. de elem.; a - tabloul, k - pozitia elem. cautat;
                                                                                         // la iesire> n - nr. de elem.; a - tablou; F-a return 1/0 Ok
int Clasificare(int n, int a[], int &fslab, int &slab, int &med, int &mare, int &fmare); // la intrare> n - nr. de elem.; la iesire> a - tabloul; F-a return cate loturi sunt in fiecare categorie
int Individual(int n, int a[]);                                                          // la intrare> n - nr. de elem.; la iesire> a - tabloul; F-a return procentul min din max
using namespace std;

int main()
{
    int optiune;
    int n = 100;
    int aria[DIM] = {14, 8, 21, 6, 17, 12, 9, 19, 7, 15, 11, 22, 5, 28, 3, 35, 1, 10, 18, 13, 16, 20};
    int k;
    int fslab = 0, slab = 0, med = 0, mare = 0, fmare = 0;
    system("color F0");
    cout << "Proiect nr. 2, elaborat de Terentii Iulian!" << endl;
    cout << "Tema: Loturi de pamint" << endl;
    cout << "Cate loturi? ";
    cin >> n;
    Ready(n, aria);

    do
    {
        system("cls");

        cout << "\n 1. Cea mai mica/mare arie";
        cout << "\n 2. Media ariilor";
        cout << "\n 3. Aranjare";
        cout << "\n 4. Rotire";
        cout << "\n 5. Cautare";
        cout << "\n 6. Inserare";
        cout << "\n 7. Eliminare";
        cout << "\n 8. Clasificare";
        cout << "\n 9. Individual";
        cout << "\n 0. Stop";
        cout << "\n\n\t Alege (de la 0 la 9) ->";

        cin >> optiune;

        switch (optiune)
        {
        case 1:
            PreView(n, aria, "initiala");
            cout << "\n Cea mai mica arie> " << Minim(n, aria) << " soci";
            cout << "\n Cea mai mare arie> " << Maxim(n, aria) << " soci";
            break;
        case 2:
            PreView(n, aria, "initiala");
            cout << "\n Aria medie> " << fixed << setprecision(2) << Media(n, aria) << " soci";
            break;
        case 3:
            PreView(n, aria, "initiala");
            cout << "\n Ati ales: Aranjare" << endl;

            if ((k = Arrange(n, aria)))
            {
                PreView(n, aria, "sortata");
                cout << "\nNr. de interschimbari: " << k;
            }
            else
            {
                cout << "\n Nu sunt modificari";
            }
            break;
        case 4:
            PreView(n, aria, "initiala");
            cout << "\n Ati ales: Rotire" << endl;

            if ((k = Rotate(n, aria)))
                PreView(n, aria, " dupa rotire la dreapta");
            else
                cout << "Tabloul are un element (la rotire nu se schimba nimic)";
            break;
        case 5:
            PreView(n, aria, "initiala");
            cout << "\n Ati ales: Cautare" << endl;
            cout << "Dati aria de cautat: ";
            cin >> k;
            if (Find(n, aria, k) == -1)
                cout << "\n Lotul nu exista in tablou.";
            else
                cout << "\n Lotul exista in tablou.";
            break;
        case 6:
            PreView(n, aria, "initiala");
            cout << "\n Ati ales: Inserare" << endl;
            cout << "Dati aria de inserat: ";
            cin >> k;
            if (Insert(n, aria, k))
                PreView(n, aria, "cu valoarea inserata");
            else
                cout << "Nu se poate adauga";
            break;
        case 7:
            PreView(n, aria, "initiala");
            cout << "\n Ati ales: Eliminare" << endl;
            cout << "Dati aria de eliminat: ";
            cin >> k;
            Remove(n, aria, k);
            PreView(n, aria, "cu valoarea eliminata");

            break;
        case 8:
            PreView(n, aria, "initiala");
            cout << "\n Ati ales: Clasificare" << endl;
            Clasificare(n, aria, fslab, slab, med, mare, fmare);
            cout << "\n Clasificarea loturilor dupa arie:";
            if (fslab)
                cout << "\n Loturi cu aria foarte mica (<3 soci): " << fslab;
            if (slab)
                cout << "\n Loturi cu aria mica (3-8 soci): " << slab;
            if (med)
                cout << "\n Loturi cu aria medie (8-15 soci): " << med;
            if (mare)
                cout << "\n Loturi cu aria mare (15-25 soci): " << mare;
            if (fmare)
                cout << "\n Loturi cu aria foarte mare (>=25 soci): " << fmare;

            break;
        case 9:
            PreView(n, aria, "initiala");
            cout << "\n Ati ales: Individual" << endl;
            cout << "Aria minima reprezinta " << Individual(n, aria) << "(%) din aria maxima" << endl;
            break;
        case 0:
            cout << "Programul se inchide...";
            break;
        default:
            cout << "Optiune invalida! Incearca din nou.";
        }
        getch();
    } while (optiune);

    return 0;
}
int Ready(int n, int a[])
{
    int key;
    int i;
    cout << "De unde citim: ";
    cout << "\n1. De la tastatura";
    cout << "\n2. De generat aleator";
    cout << "\n3. De generat intr-un mod special";
    cout << "\n4. Din fisier";
    cout << "\n5. Implicit";
    cout << "\n\n\t Alege -> ";
    cin >> key;
    srand(time(0));
    for (i = 0; i < n; i++)
    {
        switch (key)
        {
        case 1:
            do
            {
                cout << "Aria lotului cu nr. " << i + 1 << " (soci): ";
                cin >> a[i];
            } while (a[i] < 1 || a[i] > MAX);
            break;
        case 2:
            a[i] = rand() % 50 + 1;
            break;
        case 3:
            a[i] = (i + 1) * 3;
            break;
        case 4:
            FILE *f;
            f = fopen("loturi.txt", "r");
            fscanf(f, "%d", &a[i]);
            fclose(f);
            break;
        case 5:
            cout << "Tablou implicit";
            break;
        }
    }
    return 1;
}
void PreView(int n, int a[], char sir[])
{
    int i;
    cout << "\n Lista de arii " << sir << endl;
    for (i = 0; i < n; i++)
    {
        cout << setw(12) << a[i];
        if ((i + 1) % 10 == 0)
            cout << endl;
    }
}
int Minim(int n, int a[])
{
    int i, aux;
    aux = a[0];
    for (i = 1; i < n; i++)
    {
        if (a[i] < aux)
            aux = a[i];
    }
    return aux;
}
int Maxim(int n, int a[])
{
    int i, aux;
    aux = a[0];
    for (i = 1; i < n; i++)
    {
        if (a[i] > aux)
            aux = a[i];
    }
    return aux;
}
float Media(int n, int a[])
{
    int i, aux;
    aux = a[0];
    for (i = 1; i < n; i++)
    {
        aux += a[i];
    }
    return aux / n;
}
int Arrange(int n, int a[])
{
    int temp;
    int k = 0;

    if (n > 1)
    {
        for (int i = 0; i < n - 1; i++)
        {
            for (int j = 0; j < n - i - 1; j++)
            {
                if (a[j] > a[j + 1])
                {
                    temp = a[j];
                    a[j] = a[j + 1];
                    a[j + 1] = temp;
                    k++;
                }
            }
        }
    }
    else
        return 0;

    return k;
}
int Rotate(int n, int a[])
{
    if (n > 1)
    {
        int ultim = a[n - 1];

        for (int i = n - 1; i > 0; i--)
            a[i] = a[i - 1];

        a[0] = ultim;
    }
    else
        return 0;

    return 1;
}
int Find(int n, int a[], int k)
{
    for (int i = 0; i < n; i++)
    {
        if (a[i] == k)
        {
            return i;
        }
    }

    return -1;
}
int Insert(int &n, int a[], int k)
{
    if (n >= DIM)
        return 0;
    a[n] = k;
    n++;

    return 1;
}
int Remove(int &n, int a[], int k)
{
    if (n == 0)
        return 0;
    int poz = Find(n, a, k);

    if (poz == -1)
        return 0;

    for (int i = poz; i < n - 1; i++)
        a[i] = a[i + 1];

    n--;

    return 1;
}
int Clasificare(int n, int a[], int &fslab, int &slab, int &med, int &mare, int &fmare)
{
    for (int i = 0; i < n; i++)
    {
        if (a[i] < 3)
            fslab++;
        else if (a[i] < 8)
            slab++;
        else if (a[i] < 15)
            med++;
        else if (a[i] < 25)
            mare++;
        else
            fmare++;
    }

    return 1;
}
int Individual(int n, int a[])
{
    if (n > 1)
        return Minim(n, a) / Maxim(n, a) * 100;
    return -1;
}
