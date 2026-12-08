#include<stdio.h>
#include"digitpet.h"
#include<string.h>
int main()
{
Sayhello();
Drawpets();
pet newpet;
int n;
char inputname[21];
printf("Now please input your pet's name(No more than 20 words)\n");
scanf("%s",inputname);
getpetsname(inputname,&newpet);
printf("How many times you want to train(from 0 to ten)");
while(1)
{
    if(scanf("%d",&n)!=1)
    {   
        printf("not number,please input again!\n");
        int ch;
        while((ch=getchar())!='\n'&&ch!=EOF){}
        continue;
    }
    if(n<0 || n>10)
    {
        printf("out of range,please input again\n");
        continue;
    }
    if(n>=0 &&n<=10)
    {
        printf("valid input\n");
        break;
    }
}
int Exp=20*n;
printf("Your cute %s now expected exp is %d",newpet.name,Exp);
    



}
