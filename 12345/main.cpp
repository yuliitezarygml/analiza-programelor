// 18. Loturi de pamint. Se dau 18 loturi cu date despre proprietari,
// tip teren, evaluari si arie. Sa se creeze fisier binar si sa se afiseze.
// Elaborat de Terentii Iulian. Varianta 18.

#include <iostream>
#include <stdio.h>
#include <string.h>
#include <conio.h>
#include "vlot.h"

using namespace std;

void Creare()
{
    FILE *f = fopen("loturi.bin", "wb");
    FILE *ft = fopen("loturi.txt", "r");

    if (!ft || !f) {
        cout << "Eroare la deschiderea fisierelor!" << endl;
        return;
    }
 
    
    char prenume[30];
    Lot lot;
    int nr = 0;

    // Citim 15 campuri: ID, Nume, Prenume, Zi, Lu, An, TipTeren, AniFolosinta, 5 Evaluari, Categorie, Aria
    while(fscanf(ft, "%d %s %s %d %d %d %s %d %d %d %d %d %d %s %d",
                 &lot.id, lot.proprietar, prenume, &lot.dn.zi, &lot.dn.luna, &lot.dn.an,
                 lot.tip_teren, &lot.ani_folosinta,
                 &lot.evaluari[0], &lot.evaluari[1], &lot.evaluari[2],
                 &lot.evaluari[3], &lot.evaluari[4],
                 lot.categorie, &lot.aria) == 15)
    {
        strcat(lot.proprietar, " ");
        strcat(lot.proprietar, prenume);

        float suma = 0;
        for(int i = 0; i < 5; i++) suma += lot.evaluari[i];
        lot.scor_calitate = suma / 5.0;

        fwrite(&lot, sizeof(Lot), 1, f);
        nr++;
    }

    fclose(f); fclose(ft);
    cout << "Succes! " << nr << " loturi au fost procesate." << endl;
    getch();
}

void Afisare()
{
    FILE *f = fopen("loturi.bin", "rb");
    if (!f) return;

    Lot lot;
    cout << "\n========================== LOTURI DE PAMINT ==========================\n";
    cout << "ID  | Proprietar             | Tip        | Categ. | Aria    | Scor\n";
    cout << "---------------------------------------------------------------------\n";

    while(fread(&lot, sizeof(Lot), 1, f) > 0)
    {
        printf("%-3d | %-22s | %-10s | %-6s | %-7d | %.2f\n",
               lot.id, lot.proprietar, lot.tip_teren, lot.categorie, lot.aria, lot.scor_calitate);
    }

    fclose(f);
    cout << "=====================================================================\n";
    getch();
}

int main() {
    Creare();
    Afisare();
    return 0;
}
