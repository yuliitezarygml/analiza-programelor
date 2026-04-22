#include <iostream>
#include <iomanip>
#include <cstring>
#define DIM 100
#define NF 100
#define MAX_INALTIME 220
#define MIN_INALTIME 140

// interfata programului
int Ready(int n, int m, int a[DIM][NF]);                      // la intrare n, m - nr de sportivi/sezoane; la iesire a - matrice; functia returneaza 1/0 daca e ok
void PreView(int n, int m, int a[DIM][NF], const char sir[]); // la intrare n, m - nr de elemente; a - matrice;
int Minim(int n, int m, int a[DIM][NF]);                      // la intrare n, m - nr de elemente; a - matrice; functia returneaza elementul minim
int Maxim(int n, int m, int a[DIM][NF]);                      // la intrare n, m - nr de elemente; a - matrice; functia returneaza elementul maxim
void Position(int n, int m, int a[DIM][NF], int k);
int AddColumn(int n, int &m, int a[DIM][NF]);                 // adauga coloana cu cea mai mare inaltime (pe sportivi)
int AddLine(int &n, int m, int a[DIM][NF]);                   // adauga linie cu suma totala a inaltimilor (pe sezoane)
void ArangeLineByColumn(int n, int m, int a[DIM][NF]);        // aranjare dupa coloana adaugata
void ArangeLineByName(int n, int m, int a[DIM][NF]);          // aranjare dupa denumirea sportivilor
int Generate(int n, int m, int a[DIM][NF]);                   // generare de matrice speciala
int Find(int n, int m, int a[DIM][NF], int k);                // cautare dupa valoare; returneaza linia / -1
int Clasificare(int n, int m, int a[DIM][NF]);                // clasificare inaltimi pe categorii
int Individual(int n, int m, int a[DIM][NF]);                 // functia individuala

using namespace std;

char sportivi[DIM][21] = {"Ionescu", "Popescu", "Georgescu", "Dumitrescu", "Popa"};
char sezoane[NF][21] = {"2020", "2021", "2022", "2023"};

int main()
{
    int optiune;
    int n = 5, m = 4;
    int inaltimi[DIM][NF] = {{175, 176, 177, 178},
                             {160, 162, 163, 165},
                             {182, 183, 184, 185},
                             {155, 156, 157, 158},
                             {190, 191, 193, 195}};
    int k;

    cout << "Proiect nr. 6, elaborat de Terentii Iulian!" << endl;
    cout << "Tema: Inaltimea sportivilor" << endl;

    do
    {
        cout << "\n 1. Minim/Maxim (Cea mai mica/mare inaltime si pozitia)";
        cout << "\n 2. Adauga o coloana cu cea mai mare inaltime (pe sportivi)";
        cout << "\n 3. Adauga o linie cu suma totala a inaltimilor (pe sezoane)";
        cout << "\n 4. Aranjare (dupa coloana adaugata)";
        cout << "\n 5. Aranjare (dupa numele sportivilor)";
        cout << "\n 6. Generare de matrice speciala";
        cout << "\n 7. Cautare (dupa inaltime)";
        cout << "\n 8. Clasificare";
        cout << "\n 9. Individual";
        cout << "\n 0. Stop";
        cout << "\n\n\t Alege (de la 0 la 9) ->";

        cin >> optiune;

        PreView(n, m, inaltimi, "curenta");

        switch (optiune)
        {
        case 1:
            cout << "\n Cea mai mica inaltime: " << Minim(n, m, inaltimi);
            Position(n, m, inaltimi, Minim(n, m, inaltimi));
            cout << "\n Cea mai mare inaltime: " << Maxim(n, m, inaltimi);
            Position(n, m, inaltimi, Maxim(n, m, inaltimi));
            break;
        case 2:
            if (AddColumn(n, m, inaltimi)) {
                cout << "\n Coloana cu maximul pe sportivi a fost adaugata.";
                PreView(n, m, inaltimi, "finala");
            }
            break;
        case 3:
            if (AddLine(n, m, inaltimi)) {
                cout << "\n Linia cu suma totala a inaltimilor a fost adaugata.";
                PreView(n, m, inaltimi, "finala");
            }
            break;
        case 4:
            ArangeLineByColumn(n, m, inaltimi);
            cout << "\n Tabloul sortat dupa coloana adaugata:";
            PreView(n, m, inaltimi, "sortata dupa coloana adaugata");
            break;
        case 5:
            ArangeLineByName(n, m, inaltimi);
            cout << "\n Tabloul sortat dupa numele sportivilor:";
            PreView(n, m, inaltimi, "sortata dupa numele sportivilor");
            break;
        case 6:
            Generate(n, m, inaltimi);
            cout << "\n Tabloul generat special:";
            PreView(n, m, inaltimi, "generata special");
            break;
        case 7: {
            cout << "\n Introduceti valoarea de cautat: ";
            cin >> k;
            int linie = Find(n, m, inaltimi, k);
            if (linie == -1)
                cout << "\n Inaltimea " << k << " nu a fost gasita in matrice.";
            else
                cout << "\n Inaltimea " << k << " se afla la linia " << linie + 1 << " (" << sportivi[linie] << ").";
            break;
        }
        case 8:
            Clasificare(n, m, inaltimi);
            break;
        case 9:
            Individual(n, m, inaltimi);
            break;
        case 0:
            cout << "Programul se inchide..." << endl;
            break;
        default:
            cout << "Optiune invalida! Incearca din nou." << endl;
        }
    } while (optiune);

    return 0;
}

int Ready(int n, int m, int a[DIM][NF])
{
    int key;
    cout << "De unde citim: ";
    cout << "\n1. De la tastatura";
    cout << "\n2. De generat aleator";
    cout << "\n3. De generat intr-un mod special";
    cout << "\n4. Implicit";
    cout << "\n\n\t Alege -> ";
    cin >> key;
    srand(time(nullptr));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
        {
            switch (key)
            {
            case 1:
                do
                {
                    cout << "Inaltimea sportivului " << sportivi[i] << " in sezonul " << sezoane[j] << " (cm): ";
                    cin >> a[i][j];
                } while (a[i][j] < MIN_INALTIME || a[i][j] > MAX_INALTIME);
                break;
            case 2:
                a[i][j] = rand() % (MAX_INALTIME - MIN_INALTIME + 1) + MIN_INALTIME;
                break;
            case 3:
                a[i][j] = MIN_INALTIME + (i * 5 + j * 2) % (MAX_INALTIME - MIN_INALTIME + 1);
                break;
            case 4:
                cout << "Tablou implicit";
                break;
            default:
                cout << "Optiune invalida!" << endl;
                break;
            }
        }
    return 1;
}

void PreView(int n, int m, int a[DIM][NF], const char sir[])
{
    cout << "\n Lista de inaltimi a sportivilor (" << sir << "): ";
    for (int i = 0; i < n; i++)
    {
        cout << "\n  " << setw(12) << sportivi[i] << " |";
        for (int j = 0; j < m; j++)
            cout << setw(6) << a[i][j];
    }
    cout << endl;
}

int Minim(int n, int m, int a[DIM][NF])
{
    int aux = a[0][0];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (a[i][j] < aux)
                aux = a[i][j];
    return aux;
}

int Maxim(int n, int m, int a[DIM][NF])
{
    int aux = a[0][0];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (a[i][j] > aux)
                aux = a[i][j];
    return aux;
}

void Position(int n, int m, int a[DIM][NF], int k)
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (a[i][j] == k)
                cout << "\n  Sportiv: " << sportivi[i] << ", sezon: " << sezoane[j];
}

int AddColumn(int n, int &m, int a[DIM][NF])
{
    for (int i = 0; i < n; i++)
    {
        int aux = a[i][0];
        for (int j = 1; j < m; j++)
            if (a[i][j] > aux)
                aux = a[i][j];
        a[i][m] = aux;
    }
    m++;
    return 1;
}

int AddLine(int &n, int m, int a[DIM][NF])
{
    for (int j = 0; j < m; j++)
    {
        int sum = 0;
        for (int i = 0; i < n; i++)
            sum += a[i][j];
        a[n][j] = sum;
    }
    n++;
    return 1;
}

void ArangeLineByColumn(int n, int m, int a[DIM][NF])
{
    int col = m - 1;
    bool change;
    do
    {
        change = false;
        for (int i = 0; i < n - 1; i++)
        {
            if (a[i][col] > a[i + 1][col])
            {
                for (int j = 0; j < m; j++)
                {
                    int temp = a[i][j];
                    a[i][j] = a[i + 1][j];
                    a[i + 1][j] = temp;
                }
                char tmpName[21];
                strcpy(tmpName, sportivi[i]);
                strcpy(sportivi[i], sportivi[i + 1]);
                strcpy(sportivi[i + 1], tmpName);
                change = true;
            }
        }
    } while (change);
}

void ArangeLineByName(int n, int m, int a[DIM][NF])
{
    bool change;
    do
    {
        change = false;
        for (int i = 0; i < n - 1; i++)
        {
            if (strcmp(sportivi[i], sportivi[i + 1]) > 0)
            {
                for (int j = 0; j < m; j++)
                {
                    int temp = a[i][j];
                    a[i][j] = a[i + 1][j];
                    a[i + 1][j] = temp;
                }
                char tmpName[21];
                strcpy(tmpName, sportivi[i]);
                strcpy(sportivi[i], sportivi[i + 1]);
                strcpy(sportivi[i + 1], tmpName);
                change = true;
            }
        }
    } while (change);
}

int Generate(int n, int m, int a[DIM][NF])
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            a[i][j] = MIN_INALTIME + (i * 5 + j * 2) % (MAX_INALTIME - MIN_INALTIME + 1);
    return 1;
}

int Find(int n, int m, int a[DIM][NF], int k)
{
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (a[i][j] == k)
                return i;
    return -1;
}

int Clasificare(int n, int m, int a[DIM][NF])
{
    const int left = MIN_INALTIME, right = MAX_INALTIME;
    int pitic = 0, scund = 0, med = 0, inalt = 0, gigantism = 0;
    int subInterval = 0, supraInterval = 0;

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
        {
            if (a[i][j] < left)
                subInterval++;
            else if (a[i][j] > right)
                supraInterval++;

            if (a[i][j] < 150)                          pitic++;
            else if (a[i][j] >= 150 && a[i][j] < 170)  scund++;
            else if (a[i][j] >= 170 && a[i][j] < 180)  med++;
            else if (a[i][j] >= 180 && a[i][j] < 200)  inalt++;
            else if (a[i][j] >= 200)                    gigantism++;
        }

    cout << "\n Interval admisibil: [" << left << ", " << right << "]";
    cout << "\n Sub intervalul admisibil (<"  << left  << "): " << subInterval  << " inregistrari";
    cout << "\n Peste intervalul admisibil (>" << right << "): " << supraInterval << " inregistrari";
    cout << "\n --- Clasificare pe categorii ---";
    if (pitic)     cout << "\n Pitici    (<150):      " << pitic     << " sportivi";
    if (scund)     cout << "\n Scunzi    [150-170):   " << scund     << " sportivi";
    if (med)       cout << "\n Medii     [170-180):   " << med       << " sportivi";
    if (inalt)     cout << "\n Inalti    [180-200):   " << inalt     << " sportivi";
    if (gigantism) cout << "\n Gigantism (>=200):     " << gigantism << " sportivi";
    cout << endl;

    return 1;
}

int Individual(int n, int m, int a[DIM][NF])
{
    cout << "\n Inaltimea medie pe sportiv (peste toate sezoanele):";
    for (int i = 0; i < n; i++)
    {
        float sum = 0;
        for (int j = 0; j < m; j++)
            sum += a[i][j];
        float medie = sum / m;
        cout << "\n  " << setw(12) << sportivi[i] << "  ->  medie = " << fixed << setprecision(2) << medie << " cm";
    }
    cout << endl;
    return 1;
}