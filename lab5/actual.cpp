#include <iostream>
#include <stdio.h>
#include <string.h>
#include <conio.h>
#include "lot.h"

using namespace std;

void Creare()
{
    FILE *f, *ft;
    ft = fopen("loturi.txt", "r");
    if(ft == NULL) { cout << "Eroare: fisierul loturi.txt nu a fost gasit!" << endl; getch(); return; }
    f = fopen("loturi.in", "wb");
    if(f == NULL) { cout << "Eroare: nu pot crea loturi.in!" << endl; fclose(ft); getch(); return; }
    Lot lot; char prenume[21];
    while(fscanf(ft, "%d %s %s %d %f",
                 &lot.id, lot.proprietar, prenume,
                 &lot.luna_nastere, &lot.aria) != EOF) {
                    strcat(lot.proprietar, " ");
                    strcat(lot.proprietar, prenume);
                    cout << lot.proprietar << endl;
                    fwrite(&lot, sizeof(Lot), 1, f);
                 }
    cout << "Fisierul binar a fost creat!"; getch();
    fclose(ft);
    fclose(f);
}

void Afisare()
{
    FILE *f; int n = 0;
    f = fopen("loturi.in", "rb");
    if(f == NULL) { cout << "Eroare: fisierul loturi.in nu exista! Folositi mai intai optiunea 1 (Creare)." << endl; getch(); return; }
    Lot lot;
    printf("\n%c%-4s%c%-4s%c%-22s%c%-6s%c%-10s%c",
           186, " Nr", 179, " ID", 179, " Proprietar", 179, " Luna", 179, " Aria", 186);
    while(fread(&lot, sizeof(Lot), 1, f) > 0)
    {
        n++;
        printf("\n%c %3d %c %3d %c %-20.20s %c %4d %c %8.2f %c",
               186, n, 179, lot.id, 179, lot.proprietar, 179,
               lot.luna_nastere, 179, lot.aria, 186);
    }
    printf("\n");
    getch();
    fclose(f);
}

void Adaugare()
{
    FILE *f, *ft;
    ft = fopen("loturi.txt", "r");
    if(ft == NULL) { cout << "Eroare: fisierul loturi.txt nu a fost gasit!" << endl; getch(); return; }
    f = fopen("loturi.in", "rb+");
    if(f == NULL) { cout << "Eroare: fisierul loturi.in nu exista! Folositi mai intai optiunea 1 (Creare)." << endl; fclose(ft); getch(); return; }
    Lot lot; char prenume[21];
    fseek(f, 0, 2);
    int n = ftell(f)/sizeof(Lot);
    cout << " n= " << n << ". " << endl;
    while(fscanf(ft, "%d %s %s %d %f",
                 &lot.id, lot.proprietar, prenume,
                 &lot.luna_nastere, &lot.aria) != EOF) {
                    n++;
                    strcat(lot.proprietar, " ");
                    strcat(lot.proprietar, prenume);
                    cout << n << ". " << lot.proprietar << endl;
                    fwrite(&lot, sizeof(Lot), 1, f);
                 }
    cout << "Adaugare reusita!"; getch();
    fclose(ft);
    fclose(f);
}

void Modificare()
{
    FILE *f;
    f = fopen("loturi.in", "rb+");
    if(f == NULL) { cout << "Eroare: fisierul loturi.in nu exista!" << endl; getch(); return; }
    Lot lot;
    int id_cautat;
    cout << "Introduceti ID-ul lotului pentru modificare: ";
    cin >> id_cautat;
    int gasit = 0;
    while(fread(&lot, sizeof(Lot), 1, f) > 0) {
        if(lot.id == id_cautat) {
            gasit = 1;
            printf("Lot gasit: %s, aria=%.2f\n", lot.proprietar, lot.aria);
            cout << "Introduceti noua arie: ";
            cin >> lot.aria;
            fseek(f, -(long)sizeof(Lot), SEEK_CUR);
            fwrite(&lot, sizeof(Lot), 1, f);
            cout << "Modificare reusita!" << endl;
            break;
        }
    }
    if(!gasit) cout << "Lotul cu ID " << id_cautat << " nu a fost gasit!" << endl;
    getch();
    fclose(f);
}
