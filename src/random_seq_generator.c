#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <math.h>

#include "../include/utils.h"
#include "../include/random_seq_generator.h"

Sequence OptimezeSeq(char* seq, int seq_score, Residue* residues, 
    Anchor** anchors, int qtd_residues, int qtd_anchors, int* i, int* i_last_it, int* i_seq)
{
    int score_rand_seq, i_noSuccess = 0, delta;
    char aa;
    double T = T_INIT, p, rand_num;  
    Sequence new_seq;

    new_seq.seq = malloc(sizeof(char)*500);
    strcpy(new_seq.seq, seq);
    new_seq.score = seq_score;

    *i = 0;
    *i_last_it = 0;
    *i_seq = 0;

    //printf("%d %s\n", seq_score, seq);
    
    while (T > T_MIN && i_noSuccess < MAXIT)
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

Sequence** GenerateSequences(const int num_seq, const int size)
// Generates a random sequence of size n
{
    Sequence** seqs = malloc(num_seq*sizeof(Sequence*));

    for (int i = 0; i < num_seq; i++){
        seqs[i] = malloc(sizeof(Sequence));
        seqs[i]->seq = malloc((size+1)*sizeof(char));
        if (i == 9)
        {
            int t = 0;
        }
        
        for (int j = 0; j < size; j++)
            seqs[i]->seq[j] = num2aa(RandomNumGen());
        seqs[i]->seq[size] = '\0'; 
    }

    return seqs;
}

void RandomSeqGen(Sequence** seqs, const int n, Residue* residues, 
    Anchor** anchors, int qtd_residues, int qtd_anchors)
{
    clock_t start_time = clock();
    FILE *out_file = fopen("out.txt", "w");

    Sequence new_seq;

    char in_file_line[600], seq_name[50], seq[500];
    int i, i_last_it, i_seq;

    WriteHeader(out_file);

    for(int k = 0; k < n; k++)
    {
        seqs[k]->score = ComputeScore(seqs[k]->seq, residues, anchors, qtd_residues, qtd_anchors);
        new_seq = OptimezeSeq(seqs[k]->seq, seqs[k]->score, residues, anchors, qtd_residues, qtd_anchors, &i, &i_last_it, &i_seq);

        fprintf(out_file, "Score %d\n%s\n", seqs[k]->score, seqs[k]->seq);
        fprintf(out_file, "Optimized Sequence - Score %d\n%s\n", new_seq.score, new_seq.seq);
        fprintf(out_file, "%d - i, %d - i_seq, %d - i_last_it\n\n\n", i, i_seq, i_last_it);
    }

    clock_t end_time = clock();
    double elapsed_ticks = (double)(end_time - start_time);
    double execution_time_seconds = elapsed_ticks / CLOCKS_PER_SEC;
    fprintf(out_file,"Execution time: %f seconds\n", execution_time_seconds);
    fclose(out_file);
}