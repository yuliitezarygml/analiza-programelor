#include <iostream>
#include <stdio.h>
#include <string.h>
#include <conio.h>
#include "vstudent.h"

using namespace std;

void Creare()
{
    FILE *f, *ft;
    ft = fopen("vstudent1.txt", "r");
    f = fopen("vstudent1.in", "wb");
    Student st; char imea[21];
    while(fscanf(ft, "%d %s %s %d %d %d %d %f",
                 &st.id, st.nume, imea, &st.dn.zi, &st.dn.luna, &st.dn.an,
                 &st.sem, &st.media) != EOF) {
                    strcat(st.nume, " ");
                    strcat(st.nume, imea);
                    cout << st.nume << endl;
                    fwrite(&st, sizeof(Student), 1, f);
                 }
    cout << "it's Ok"; getch();
    fclose(f);
}
void Afisare()
{
    FILE *f; int n = 0;
    f = fopen("vstudent1.in", "rb");
    Student st;
    while(fread(&st, sizeof(Student), 1, f) > 0)
    {
        n++;
        printf("\n%c %3d %c %3d %c %-20.20s %c %02d.%02d.%4d %c %d %c %5.2f %c",
               186, n, 179, st.id, 179, st.nume, 179, st.dn.zi, st.dn.luna, st.dn.an,
                179, st.sem, 179, st.media, 186);
    }
    getch();
    fclose(f);
}
void Adaugare()
{
    FILE *f, *ft;
    ft = fopen("vstudent1.txt", "r");
    f = fopen("vstudent1.in", "rb+");
    Student st; char imea[21];
    fseek(f, 0, 2);
    int n = ftell(f)/sizeof(Student);
    cout << " n= " << n << ". " << endl;
    while(fscanf(ft, "%d %s %s %d %d %d %d %f",
                 &st.id, st.nume, imea, &st.dn.zi, &st.dn.luna, &st.dn.an,
                 &st.sem, &st.media) != EOF) {
                    n++;
                    strcat(st.nume, " ");
                    strcat(st.nume, imea);
                    cout << n << ". " << st.nume << endl;
                    fwrite(&st, sizeof(Student), 1, f);
                 }
    cout << "it's Ok"; getch();
    fclose(f);

}
void Modificare()
{

}
