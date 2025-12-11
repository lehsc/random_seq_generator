#ifndef SCORE_CALC
#define SCORE_CALC

#include "pos_scores_getter.h"
#include "pair_scores_getter.h"

int ComputeScore(char* sequence, Residue* residues, Anchor** anchors, int qtd_residues, int qtd_anchors);
void ComputeSequencesScores(const char* seq_file, const char* out_file_name, Residue* residues, 
    Anchor** anchors, int qtd_residues, int qtd_anchors);

#endif