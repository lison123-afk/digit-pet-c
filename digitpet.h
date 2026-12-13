#ifndef PET_H
#define PET_H
typedef struct 
{
    int HP;
    int Energy;
    int Hunger;
    int Exp;
    char name[21];
}pet;
void Sayhello();
void Drawpets();
void getpetsname(char name[],pet *p);
void feed(pet *p,int val);
void rest(pet *p,int val);
void exercise(pet *p);
void menuprint();
void showstatus(pet *p);
#endif
