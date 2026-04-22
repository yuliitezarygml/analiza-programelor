#include <iostream>
#include <stdio.h>
#include <string.h>
#include <conio.h>
#include "lot.h"

using namespace std;

void SortAria()
{
    FILE *f;
    f = fopen("loturi.in", "rb+");
    if(f == NULL) { cout << "Eroare: fisierul loturi.in nu exista!" << endl; getch(); return; }
    Lot lot1, lot2;
    int n = 0;
    fseek(f, 0, 2);
    n = ftell(f) / sizeof(Lot);
    for(int i = 0; i < n - 1; i++) {
        for(int j = i + 1; j < n; j++) {
            fseek(f, i * sizeof(Lot), SEEK_SET);
            fread(&lot1, sizeof(Lot), 1, f);
            fseek(f, j * sizeof(Lot), SEEK_SET);
            fread(&lot2, sizeof(Lot), 1, f);
            if(lot1.aria > lot2.aria) {
                fseek(f, i * sizeof(Lot), SEEK_SET);
                fwrite(&lot2, sizeof(Lot), 1, f);
                fseek(f, j * sizeof(Lot), SEEK_SET);
                fwrite(&lot1, sizeof(Lot), 1, f);
            }
        }
    }
    cout << "Sortare dupa arie efectuata!" << endl;
    getch();
    fclose(f);
}

void SortNume()
{
    FILE *f;
    f = fopen("loturi.in", "rb+");
    if(f == NULL) { cout << "Eroare: fisierul loturi.in nu exista!" << endl; getch(); return; }
    Lot lot1, lot2;
    int n = 0;
    fseek(f, 0, 2);
    n = ftell(f) / sizeof(Lot);
    for(int i = 0; i < n - 1; i++) {
        for(int j = i + 1; j < n; j++) {
            fseek(f, i * sizeof(Lot), SEEK_SET);
            fread(&lot1, sizeof(Lot), 1, f);
            fseek(f, j * sizeof(Lot), SEEK_SET);
            fread(&lot2, sizeof(Lot), 1, f);
            if(strcmp(lot1.proprietar, lot2.proprietar) > 0) {
                fseek(f, i * sizeof(Lot), SEEK_SET);
                fwrite(&lot2, sizeof(Lot), 1, f);
                fseek(f, j * sizeof(Lot), SEEK_SET);
                fwrite(&lot1, sizeof(Lot), 1, f);
            }
        }
    }
    cout << "Sortare dupa nume efectuata!" << endl;
    getch();
    fclose(f);
}

void ValoareMedie()
{
    FILE *f;
    f = fopen("loturi.in", "rb");
    if(f == NULL) { cout << "Eroare: fisierul loturi.in nu exista!" << endl; getch(); return; }
    Lot lot;
    float suma = 0;
    int n = 0;
    while(fread(&lot, sizeof(Lot), 1, f) > 0) {
        suma += lot.aria;
        n++;
    }
    if(n > 0) {
        printf("Valoarea medie a ariei: %.2f soci\n", suma / n);
        printf("Numarul total de loturi: %d\n", n);
        printf("Suma totala a ariilor: %.2f soci\n", suma);
    } else {
        cout << "Fisierul este gol!" << endl;
    }
    getch();
    fclose(f);
}

// Lista1: Loturi cu aria mai mare decat media
void Lista1()
{
    FILE *f;
    f = fopen("loturi.in", "rb");
    if(f == NULL) { cout << "Eroare: fisierul loturi.in nu exista!" << endl; getch(); return; }
    Lot lot;
    float suma = 0;
    int n = 0;
    while(fread(&lot, sizeof(Lot), 1, f) > 0) {
        suma += lot.aria;
        n++;
    }
    if(n == 0) { cout << "Fisier gol!" << endl; getch(); fclose(f); return; }
    float media = suma / n;
    printf("Media ariei: %.2f\nLoturi cu aria > medie:\n", media);
    fseek(f, 0, SEEK_SET);
    while(fread(&lot, sizeof(Lot), 1, f) > 0) {
        if(lot.aria > media) {
            printf("  ID=%d %-20s aria=%.2f\n", lot.id, lot.proprietar, lot.aria);
        }
    }
    getch();
    fclose(f);
}

// Lista2: Loturi dupa luna de nastere a proprietarului
void Lista2()
{
    FILE *f;
    int luna;
    cout << "Introduceti luna de nastere (1-12): ";
    cin >> luna;
    f = fopen("loturi.in", "rb");
    if(f == NULL) { cout << "Eroare: fisierul loturi.in nu exista!" << endl; getch(); return; }
    Lot lot;
    int gasit = 0;
    printf("Loturi cu proprietari nascuti in luna %d:\n", luna);
    while(fread(&lot, sizeof(Lot), 1, f) > 0) {
        if(lot.luna_nastere == luna) {
            printf("  ID=%d %-20s aria=%.2f\n", lot.id, lot.proprietar, lot.aria);
            gasit = 1;
        }
    }
    if(!gasit) cout << "Nu au fost gasite loturi." << endl;
    getch();
    fclose(f);
}

// Lista3: Lotul cu aria maxima
void Lista3()
{
    FILE *f;
    f = fopen("loturi.in", "rb");
    if(f == NULL) { cout << "Eroare: fisierul loturi.in nu exista!" << endl; getch(); return; }
    Lot lot, lotMax;
    lotMax.aria = -1;
    while(fread(&lot, sizeof(Lot), 1, f) > 0) {
        if(lot.aria > lotMax.aria) {
            lotMax = lot;
        }
    }
    if(lotMax.aria >= 0) {
        printf("Lotul cu aria maxima:\n  ID=%d %-20s aria=%.2f soci\n",
               lotMax.id, lotMax.proprietar, lotMax.aria);
    } else {
        cout << "Fisier gol!" << endl;
    }
    getch();
    fclose(f);
}

// Lista4: Lotul cu aria minima
void Lista4()
{
    FILE *f;
    f = fopen("loturi.in", "rb");
    if(f == NULL) { cout << "Eroare: fisierul loturi.in nu exista!" << endl; getch(); return; }
    Lot lot, lotMin;
    lotMin.aria = 999999;
    int n = 0;
    while(fread(&lot, sizeof(Lot), 1, f) > 0) {
        n++;
        if(lot.aria < lotMin.aria) {
            lotMin = lot;
        }
    }
    if(n > 0) {
        printf("Lotul cu aria minima:\n  ID=%d %-20s aria=%.2f soci\n",
               lotMin.id, lotMin.proprietar, lotMin.aria);
    } else {
        cout << "Fisier gol!" << endl;
    }
    getch();
    fclose(f);
}

// Lista5: Numarul total de loturi
void Lista5()
{
    FILE *f;
    f = fopen("loturi.in", "rb");
    if(f == NULL) { cout << "Eroare: fisierul loturi.in nu exista!" << endl; getch(); return; }
    Lot lot;
    int n = 0;
    float suma = 0;
    while(fread(&lot, sizeof(Lot), 1, f) > 0) {
        n++;
        suma += lot.aria;
    }
    printf("Numar total de loturi: %d\n", n);
    printf("Aria totala: %.2f soci\n", suma);
    getch();
    fclose(f);
}
