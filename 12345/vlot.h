#ifndef VLOT_H_INCLUDED
#define VLOT_H_INCLUDED

struct Data {
    int zi;
    int luna;
    int an;
};

struct Lot {
    int id;
    char proprietar[60];
    struct Data dn;
    char tip_teren[20];     // Arabil, Livada, Pasune, Vie, Padure
    int ani_folosinta;
    int evaluari[5];        // evaluari ale lotului pe 5 criterii
    float scor_calitate;    // media evaluarilor
    char categorie[15];     // Mica, Medie, Mare
    int aria;               // aria in soci
};

#endif
