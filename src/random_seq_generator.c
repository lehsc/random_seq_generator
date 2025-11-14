#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <math.h>

#include "../include/random_seq_generator.h"

int RandomNumGen() 
// Generates a random number between 1 and 20
{
    return (rand() % 20) + 1;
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

RandSeq OptimezeSeq(char* seq, int seq_score, Residue* residues, 
    Anchor** anchors, int qtd_residues, int qtd_anchors, int* i, int* i_last_it, int* i_seq)
{
    int score_rand_seq, i_noSuccess = 0, delta;
    char aa;
    double T = T_INIT, p, rand_num;  
    RandSeq new_seq;

    new_seq.seq = malloc(sizeof(char)*500);
    strcpy(new_seq.seq, seq);
    new_seq.score = seq_score;

    *i = 0;
    *i_last_it = 0;
    *i_seq = 0;

    //printf("%d %s\n", seq_score, seq);
    
    while (T > T_MIN)
    {
        if (new_seq.seq[*i_last_it] == '\0')
        {
            *i_last_it = 0;
            (*i_seq)++;
            T *= T_DECAY; // decays at each rep
            continue;
        }

        if (new_seq.seq[*i_last_it] != '-')
        {
            aa = new_seq.seq[*i_last_it];
            new_seq.seq[*i_last_it] = num2aa(RandomNumGen());
            score_rand_seq = ComputeScore(new_seq.seq, residues, anchors, qtd_residues, qtd_anchors);
            delta = score_rand_seq - new_seq.score;
            
            if (delta > 0) { // success
                new_seq.score = score_rand_seq;
                i_noSuccess = 0;
            } else {
                p = exp((double)delta/T);
                rand_num = (double)rand() / RAND_MAX;

                if (rand_num < p)
                {
                    new_seq.score = score_rand_seq;
                    i_noSuccess = 0;
                } else {
                    new_seq.seq[*i_last_it] = aa;
                    if (*i_seq) i_noSuccess++;
                }
            } 
        }

        (*i)++;
        (*i_last_it)++;
    }
    
    return new_seq;
}

void RandomSeqGen(const char* seq_file, Residue* residues, 
    Anchor** anchors, int qtd_residues, int qtd_anchors)
{
    FILE *in_file = fopen(seq_file, "r");
    FILE *out_file = fopen("out.txt", "w");

    RandSeq new_seq;

    char in_file_line[600], seq_name[50], seq[500];
    int score, i, i_last_it, i_seq;

    WriteHeader(out_file);

    while (fgets(in_file_line, 600, in_file))
    {
        if (sscanf(in_file_line, "%s %s", seq_name, seq))
        {
            score = ComputeScore(seq, residues, anchors, qtd_residues, qtd_anchors);
            new_seq = OptimezeSeq(seq, score, residues, anchors, qtd_residues, qtd_anchors, &i, &i_last_it, &i_seq);
            
            fprintf(out_file, "%s - Score %d\n%s\n", seq_name, score, seq);
            fprintf(out_file, "Rand Sequence - Score %d\n%s\n", new_seq.score, new_seq.seq);
            fprintf(out_file, "%d - i, %d - i_seq and %d - i_last_it\n\n\n", i, i_seq, i_last_it);
        }
    }
    
    fclose(in_file);
    fclose(out_file);
}