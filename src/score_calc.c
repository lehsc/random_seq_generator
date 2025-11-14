#include <stdio.h>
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