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
void feed(pet *p,int val)
{
    if((p->Hunger-val)>0){
        (p->Hunger)-=val;
        printf("===feed now Hungry is %d===\n",p->Hunger);
    }
    else{
    
        p->Hunger=0;
        printf("===YOu are not hungry===\n",p->Hunger);
    }
}
void rest(pet *p,int val)
{
    if((p->Energy+val)<500)
    {
      (p->Energy)+=val;
      printf("===rest now Energy is %d===\n",p->Energy);
    }
    else{
        p->Energy=100;
        printf("===you are not tired===\n",p->Energy);
    }
}
void exercise(pet *p,int *sectime)
{  
    if((p->HP)<0||p->Energy<15)
    {
        printf("===training failed===\n");
        printf("===now exp is %d ===\n",p->Exp);
    }
    else{
        printf("===training succeeded===\n");
       (*sectime)++; 
        p->Exp+=20;
      
        p->Energy-=15;
        p->Hunger+=10;
        printf("===now exp is %d ===\n",p->Exp);
    }
}
void menuprint()
{
    printf("======================================\n");
    printf("|| choose the number you want to do ||\n");
    printf("||           0.exit the game        ||\n");
    printf("||           1.feed the pet         ||\n");
    printf("||           2.rest the pet         ||\n");
    printf("||           3.train the pet        ||\n");
    printf("||           4.show status          ||\n");
    printf("||           5.initialize sectime   ||\n");
    printf("======================================\n");
}
void showstatus(pet *p)
{
    printf("===Now your hunger is %d,energy is %d,exp is %d===\n",p->Hunger,p->Energy,p->Exp);
}
void initial_sectime(int *sectime)
{
    (*sectime)=0;
    printf("===now sectime is %d ===\n",*sectime);
}