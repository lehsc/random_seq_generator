#include <stdlib.h>
#include "../include/utils.h"

int RandomNumGen() 
// Generates a random number between 1 and 21
{
    return (rand() % 21) + 1;
}

char num2aa(int n)
// Converts a number to an aminoacid
{
    if(n==1) return ('A');
    if(n==2) return ('C');
    if(n==3) return ('D');
    if(n==4) return ('E');
    if(n==5) return ('F');
    if(n==6) return ('G');
    if(n==7) return ('H');
    if(n==8) return ('I');
    if(n==9) return ('K');
    if(n==10) return ('L');
    if(n==11) return ('M');
    if(n==12) return ('N');
    if(n==13) return ('P');
    if(n==14) return ('Q');
    if(n==15) return ('R');
    if(n==16) return ('S');
    if(n==17) return ('T');
    if(n==18) return ('V');
    if(n==19) return ('W');
    if(n==20) return ('Y');
    return('-');
}

void WriteHeader(FILE* file)
{
    fprintf(file,"================================================\n");
    fprintf(file,"=                                              =\n");
    fprintf(file,"=               Letícia dos Santos             =\n");
    fprintf(file,"=                 leh35@ufmg.br                =\n");
    fprintf(file,"=                                              =\n");
    fprintf(file,"=           Random Sequence Generator          =\n");
    fprintf(file,"=                                              =\n");
    fprintf(file,"=  Caption:                                    =\n");
    fprintf(file,"=     i - # total iteractions                  =\n");
    fprintf(file,"=     i_seq - # sequence iteractions           =\n");
    fprintf(file,"=     i_last_it - # last sequence iteractions  =\n");
    fprintf(file,"=                                              =\n");
    fprintf(file,"================================================\n\n");
}