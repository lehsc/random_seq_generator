#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#include "../include/pos_scores_getter.h"
#include "../include/pair_scores_getter.h"
#include "../include/score_calc.h"
#include "../include/random_seq_generator.h"

typedef enum _opts {
    COMPUTESCORE,
    OPTIMIZATION
} opts;

int main() {
    srand(time(NULL));
    int opt;
    char pos_scores_file[100], pairs_scores_file[100];

    printf("In the next three lines write down (separeted by line break) the\n" 
        "1) Program Option (0 - calculate score, 1 - optimization)\n"
        "2) Positions Scores Filepath\n"
        "3) Pairs Scores Filepath\n");

    scanf("%d", &opt);
    scanf("%s", pos_scores_file);
    scanf("%s", pairs_scores_file);

    int qtd_residues;
    Residue* residues = GetPosScores(pos_scores_file, &qtd_residues);

    int qtd_anchors;
    Anchor** anchors = GetPairsScores(pairs_scores_file, &qtd_anchors);
    
    clock_t start_time = clock();

    switch (opt)
    {
        case COMPUTESCORE:
            char input_file[100], output_file[100];
            printf("Sequence filepath:\n");
            scanf("%s", input_file);
            printf("Name of the output file:\n");
            scanf("%s", output_file);
            ComputeSequencesScores(input_file, output_file, residues, anchors, qtd_residues, qtd_anchors);
            break;

        case OPTIMIZATION:
            int num_seq, seq_size;
            printf("Number of sequences and size of the sequences:\n");
            scanf("%d %d", &num_seq, &seq_size);
            Sequence** seqs = GenerateSequences(num_seq, seq_size);
            RandomSeqGen(seqs, num_seq, residues, anchors, qtd_residues, qtd_anchors); 
            break;

        default:
            break;
    }  
    
    clock_t end_time = clock();
    double elapsed_ticks = (double)(end_time - start_time);
    double execution_time_seconds = elapsed_ticks / CLOCKS_PER_SEC;
    printf("Execution time: %f seconds\n", execution_time_seconds);

    return 0;
}