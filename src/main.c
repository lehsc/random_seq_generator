#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#include "../include/pos_scores_getter.h"
#include "../include/pair_scores_getter.h"
#include "../include/score_calc.h"
#include "../include/random_seq_generator.h"

int main() {
    srand(time(NULL));
    char pos_scores_file[100], pairs_scores_file[100], base_sequences[100];

    printf("In the next three lines write down (separeted by line break) the\n 1) Positions Scores Filepath\n 2) Pairs Scores Filepath\n 3) Base Sequences Filepath\n");
    scanf("%s", pos_scores_file);
    scanf("%s", pairs_scores_file);
    scanf("%s", base_sequences);

    clock_t start_time = clock();

    int qtd_residues;
    Residue* residues = GetPosScores(pos_scores_file, &qtd_residues);

    int qtd_anchors;
    Anchor** anchors = GetPairsScores(pairs_scores_file, &qtd_anchors);

    RandomSeqGen(base_sequences, residues, anchors, qtd_residues, qtd_anchors);   
    
    clock_t end_time = clock();
    double elapsed_ticks = (double)(end_time - start_time);
    double execution_time_seconds = elapsed_ticks / CLOCKS_PER_SEC;
    printf("Execution time: %f seconds\n", execution_time_seconds);

    return 0;
}