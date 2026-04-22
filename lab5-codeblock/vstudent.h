#ifndef VSTUDENT_H_INCLUDED
#define VSTUDENT_H_INCLUDED
struct Data {
    int zi;
    int luna;
    int an;
};
struct Student{
    int id;
    char nume[21];
    Data dn;
    int sem;
    float media;
};

#endif // VSTUDENT_H_INCLUDED
