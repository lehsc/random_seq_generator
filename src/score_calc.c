#include <stdio.h>
#include <time.h>
#include "../include/utils.h"
#include "../include/score_calc.h"

int CountCharacters(char* string)
// Returns the amount of characters of a string
{
    int i = 0;
    while (string[i] != '\0') i++;
    return i;
}

int ComputeScore(char* sequence, Residue* residues, Anchor** anchors, int qtd_residues, int qtd_anchors)
/*  Computes the total score for a sequence, using the 
    list of residues and anchors pairings. */
{
    int total_score = 0, seq_size = CountCharacters(sequence);

    // Pos
    for (int i = 0; i < qtd_residues; i++)
    {
        if (residues[i].pos >= seq_size) continue;
        if (sequence[residues[i].pos-1] == residues[i].aa)
            total_score += residues[i].score;
    }

    //Pairs
    for (int i = 0; i < qtd_anchors; i++)
    {
        if (anchors[i]->pos1 >= seq_size) continue;
        if (sequence[anchors[i]->pos1-1] != anchors[i]->aa1) 
            continue; // if anchor amino acid doesn't match

        for (int j = 0; j < anchors[i]->num_matches; j++) {
            if (anchors[i]->matches[j]->pos2 >= seq_size) continue;
            if (sequence[anchors[i]->matches[j]->pos2-1] == anchors[i]->matches[j]->aa2)
                total_score += anchors[i]->matches[j]->score;
        }           
    }
    
    return total_score;
}

void ComputeSequencesScores(const char* seq_file, const char* out_file_name, Residue* residues, 
    Anchor** anchors, int qtd_residues, int qtd_anchors)
/*  Computes the score for each sequence in 'seq_file',
    and registers the scores in 'out_file_name'. */
{
    clock_t start_time = clock();
    FILE *in_file = fopen(seq_file, "r");
    FILE *out_file = fopen(out_file_name, "w");

    char in_file_line[600], seq_name[50], seq[500];
    int score, i, i_last_it, i_seq;

    WriteHeader(out_file);

    while (fgets(in_file_line, 600, in_file))
    {
        if (sscanf(in_file_line, "%s %s", seq_name, seq))
        {
            score = ComputeScore(seq, residues, anchors, qtd_residues, qtd_anchors);
            fprintf(out_file, "%s - Score %d\n%s\n\n\n", seq_name, score, seq);
        }
    }
    
    clock_t end_time = clock();
    double elapsed_ticks = (double)(end_time - start_time);
    double execution_time_seconds = elapsed_ticks / CLOCKS_PER_SEC;
    fprintf(out_file, "Execution time: %f seconds\n", execution_time_seconds);

    fclose(in_file);
    fclose(out_file);
}