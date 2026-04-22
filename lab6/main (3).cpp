#include <iostream>
#include <conio.h>
#include <iomanip>
#define DIM 21
#define NF 11
// interfata programului

int Ready(int n, int m, int a[DIM][NF] ); // la intrare n, m - nr de medicamente/farmacii; la iesire a - matrice; functia returneaza 1/0 daca e ok)
void PreView(int n, int m, int a[DIM][NF], char sir[]); // la intrare n - nr de elemente; a - matrice;
int Minim(int n, int m, int a[DIM][NF]); // la intrare n, m - nr de elemente; a - matrice; functia returneaza elementul minim)
int Maxim(int n, int m, int a[DIM][NF]); // la intrare n, m - nr de elemente; a - matrice; functia returneaza elementul maxim)
void Position(int n, int m, int a[DIM][NF], int k);
int AddColumn(int n, int &m, int a[DIM][NF]); // la intrare n, m - nr de elemente; a - matrice; functia returneaza elementul maxim)
int AddLine(int &n, int m, int a[DIM][NF]); // la intrare n, m - nr de elemente; a - matrice; functia returneaza elementul maxim)
void ArangeLineByColumn(int n, int m, int a[DIM][NF]); // la intrare n - nr de elemente; a - matrice la iesire a - matrice;  //functia returneaza 1/0 daca e ok  rotire la stanga
void ArangeLineByName(int n, int m, int a[DIM][NF]); // la intrare n - nr de elemente; a - matrice la iesire a - matrice;  //functia returneaza 1/0 daca e ok  rotire la stanga

int Generate(int n, int m, int a[DIM][NF]); // la intrare n - nr de elemente; a - matrice; la iesire a - matrice schimbat;
                            //functia returneaza 1/0 daca e ok)
int Find(int n, int m, int a[DIM][NF], int k); // la intrare n - nr de elemente; a - matrice; k - elementul cautat;
                                 //functia returneaza pozitia / -1 sau n)

int Individual(int n, int m, int a[DIM][NF]);  // la intrare n - nr de elemente
                                    // la iesire n - nr de elem.; a - matrice;
                                    // functia returneaza 1/0 daca e ok)
using namespace std;

char medicamente[DIM][21] = {"aspirin","analgin","citromon","nurofen","dexolgin"};
char farmacii[NF][21] = {"Hippocrate", "FF", "GD","PM"};

int main(){


    int optiune;
    int n =5, m = 4;
    int preturi[DIM][NF] = {{621, 700, 20, 20},
                            {723, 40, 25, 20},
                            {100, 90, 58, 178},
                            {723, 723, 20, 320},
                            {400, 90, 290, 350}};
    int val;

    int gratis =0, ieftin=0, medii=0, scumpe=0, usturatoare=0;
    system("color F3");

    //cout << "Cite medicamente ? "; cin >> n;
    //cout << "Cite farmacii ? "; cin >> m;
    //Ready(n, m, preturi);
    do{
        system("cls");
        cout << "Proiect nr.6, elaborat de Terentii Iulian" << endl;
        cout << "Tema: Farmacia" << endl;
        cout << "\n 1. Minim/Maxim( Determinati cel mai mica/mare pret/pozitia)";
        cout << "\n 2. Adauga o coloana cu cel mai ieftin pret(pe medicamente) si inca o coloana cu denumirea";
        cout << "\n 3. Adauga o linie cu suma totala a preturilor(pe medicamente)";
        cout << "\n 4. Aranjare( Aranjarea dupa coloana adaugata)";
        cout << "\n 5. Aranjarea dupa denumirea medicamnetelor";
        cout << "\n 6. Generare de matrice speciala";
        cout << "\n 7. Cautare(dupa medicament)";
        cout << "\n 8. Individual";
        cout << "\n 0. Stop";
        cout << "\n\n\t Alege (de la 0 la 7) -> "; cin >> optiune;
        switch(optiune) {
            case 1:
                PreView(n,m, preturi, "initiala");
                val = Minim(n,m, preturi);
                cout << "\n Cel mai mica pret> " << val;
                Position(n,m,preturi,val);
                val = Maxim(n,m, preturi);
                cout << "\n Cel mai mare pret> " << val;
                Position(n,m,preturi,val);break;
            case 2:
                PreView(n,m, preturi, "initiala");
                AddColumn(n,m,preturi);
                PreView(n,m, preturi, "finala");
            break;

            case 0:
                return 1;break;

        }

        getch();
    }while(optiune);



    return 0;
}
int Ready(int n, int m, int a[DIM][NF]){
    int key;
    int i,j;
    cout << "De unde citim: ";
    cout << "\n1. De la tastatura";
    cout << "\n2. De generat aleator";
    cout << "\n3. De generat intr-un mod special";
    cout << "\n4. Din fisier";
    cout << "\n5. Implicit";
    cout << "\n\n\t Alege -> ";
    cin >> key;
    srand(time(0));
    for(i = 0; i < n; i++)
    for(j = 0; j< m; j++)
    {
        switch(key)
        {
        case 1:
            do
            {
                cout << "Pretul medicamentului cu nr. " << i+1 << " la Farmacia: "<< j+1 << ": ";
                cin >> a[i][j];
            }
            while(a[i][j] < -1 || a[i][j] > 1000);
            break;
        case 2:
            a[i][j] = rand() % 1001 + 1;
            break;
        case 3:
            a[i][j] = i*10 + 100%(i+1);
            break;
        /*case 4:
            FILE *f;
            f = fopen("preturi.txt", "r");
            fscanf(f, "%d", &a[i]);
            fclose(f);
            break;
        case 5:
            n = 20;
            cout << "matrice implicit";
            break;*/
        }
    }
    return 1;
}
void PreView(int n, int m, int a[DIM][NF], char sir[]){
    int i,j;
    cout << "\n matrice de preturi:" << sir <<"\n";
    for( i=0; i < n; i++){
    for( j=0; j < m; j++){
        cout << setw(12) <<  a[i][j];
        }
        cout<<endl;
    }
}
int Minim(int n, int m, int a[DIM][NF]){
    int i,j, aux;
    aux = a[0][0];
    for( i=0; i < n; i++)
    for( j=0; j < m; j++){
        if(a[i][j] < aux){
            aux = a[i][j];
        }
    }
    return aux;
}
int Maxim(int n, int m, int a[DIM][NF]){
    int i,j, aux;
    aux = a[0][0];
    for( i=0; i < n; i++)
    for( j=0; j < m; j++){
        if(a[i][j] > aux){
            aux = a[i][j];
        }
    }
    return aux;
}

void Position(int n, int m, int a[DIM][NF], int k){
    int i,j;
    for (int i = 0; i < n; i++)
    for (int j = 0; j < m; j++)
        if(a[i][j] == k)
            cout << "\nMedicamentul: " << medicamente[i] <<" la Farmacia: "<<farmacii[j];

}

int AddColumn(int n, int &m, int a[DIM][NF]){
    int i,j,aux;
    for( i=0; i < n; i++){
        aux = a[i][0];
        for( j=1; j < m; j++){
        if(a[i][j] < aux){
            aux = a[i][j];
            }
        }
        a[i][m] = aux;

    }
    m++;
    return 1;
}

/*int Media(int n, int m, int a[DIM][NF]){
    int i; float aux;
    aux = 0;
    for( i=0; i < n; i++){
        aux +=a[i];
        }
    aux /=n;
   return aux;
}*/
void Arange(int n, int m, int a[DIM][NF]){
    /*int k = 0, aux;
    bool change;
    do
    {
        k++;
        change = false;
        for(int i=0; i < n-k; i++){
            if(a[i] < a[i+1])
            {
                aux = a[i]; a[i] = a[i+1]; a[i+1] = aux;
                change = true;
            }
        }
    }while(change);*/
}

int Find(int n, int m, int a[DIM][NF], int val){
    for (int i = 0; i < n; i++)
    for (int j = 0; j < m; j++)
        if(a[i][j] == val)
            return i;
    return -1;

}

int Individual(int n, int m, int a[DIM][NF]){
    return 1;
}

