#include<stdio.h>
#include<string.h>
#include"digitpet.h"
void Sayhello()
{  
    printf("============hello!==========\n");
    printf("=====this is a digit pet!===\n");
}
void Drawpets()
{
    printf("  /\\_/\\");
    printf("\n");
    printf(" ( ^_^ )");
    printf("\n");
   printf("</_____\\>");
    printf("\n");
    printf(" |_| |_|");
    printf("\n");
    
}
void getpetsname(char name[],pet *p)
{
    strcpy(p->name,name);
}