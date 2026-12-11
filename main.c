#include<stdio.h>
#include"digitpet.h"
#include<string.h>
#include<stdlib.h>
int main()
{
Sayhello();
Drawpets();
pet newpet={.HP=80,.Exp=0,.Energy=60,.Hunger=40};

int n;
char inputname[21];
printf("===Now please input your pet's name(No more than 20 words)===\n");
scanf("%s",inputname);
getpetsname(inputname,&newpet);
printf("===How many times you want to train(from 0 to ten)===");
while(1)
{
    if(scanf("%d",&n)!=1)
    {   
        printf("===not number,please input again!===\n");
        int ch;
        while((ch=getchar())!='\n'&&ch!=EOF){}
        continue;
    }
    if(n<0 || n>10)
    {
        printf("===out of range,please input again===\n");
        continue;
    }
    if(n>=0 &&n<=10)
    {
        printf("===valid input===\n");
        break;
    }
}
int Exp=20*n;
printf("===Your cute %s now expected exp is %d===\n",newpet.name,Exp);
menuprint();

while(1)
{  int choose;
    printf("===please input your choice===\n");
    if(scanf("%d",&choose)!=1)
    {
        printf("===invalid input try again!===\n");
        fflush(stdin);
        continue;
    }
    if(choose<0 ||choose>=4)
   {
    printf("===out of range try again!===\n");
    
    continue;
   }
    switch(choose)
    {case 0:
     exit(1);
     break;
    case 1:
     feed(&newpet);
    break;
    case 2:
    rest(&newpet);
    break;
    case 3:
    exercise(&newpet);
    break;
    default:
    break;}
}


    



}
