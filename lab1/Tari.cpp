#include <iostream>
#include <iomanip>
#define MAX 500
using namespace std;
int main()
{
    system("color F0");
    int nr = 10;
    float aria;
    float minim = MAX + 1;
    float maxim = -1;
    float left = 5, right = 15;
    int mici = 0, cuprinse = 0, mari = 0;
    int fslab = 0, slab = 0, med = 0, mare = 0, fmare = 0;
    float media = 0;

    cout << "Proiect nr. 1, elaborat de Terentii Iulian!" << endl;
    cout << "Tema: Loturi de pamint" << endl;
    cout << "Cate loturi? ";
    cin >> nr;

    for (int i = 1; i <= nr; i++)
    {
        do
        {
            cout << "Indica aria lotului (in soci) cu nr. " << i << " (de la 0 la " << MAX << "): " << endl;
            cin >> aria;
        } while ((aria < 0) || (aria > MAX));
        media += aria;

        if (aria < minim)
            minim = aria;
        if (aria > maxim)
            maxim = aria;

        if (aria < left)
            mici++;
        else if (aria > right)
            mari++;
        else
            cuprinse++;

        if (aria < 3)
            fslab++;
        else if (aria < 8)
            slab++;
        else if (aria < 15)
            med++;
        else if (aria < 25)
            mare++;
        else
            fmare++;
    }

    media /= nr;
    cout << "\n1. Aria medie a loturilor este: " << fixed << setprecision(2) << media << " soci";

    cout << "\n2. Lotul cu cea mai mica arie are: " << minim << " soci";

    cout << "\nLotul cu cea mai mare arie are: " << maxim << " soci";

    cout << "\n3. Sunt " << mici << " loturi cu aria mai mica decat " << left << " soci";

    cout << "\nSunt " << cuprinse << " loturi cu aria cuprinsa intre " << left << " si " << right << " soci";

    cout << "\nSunt " << mari << " loturi cu aria mai mare decat " << right << " soci";

    cout << "\n4.";

    if (fslab)
        cout << "\nSunt " << fslab << " loturi cu aria foarte mica (<3 soci)";
    if (slab)
        cout << "\nSunt " << slab << " loturi cu aria mica (3-8 soci)";
    if (med)
        cout << "\nSunt " << med << " loturi cu aria medie (8-15 soci)";
    if (mare)
        cout << "\nSunt " << mare << " loturi cu aria mare (15-25 soci)";
    if (fmare)
        cout << "\nSunt " << fmare << " loturi cu aria foarte mare (>=25 soci)";

    cout << "\n5. Aria minima de " << minim << "(soci) constituie din aria maxima de " << maxim << "(soci) " << fixed << setprecision(4) << minim / maxim * 100 << "(%).";
    return 0;
}
