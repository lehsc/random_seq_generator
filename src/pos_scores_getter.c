#include <stdio.h>
#include <stdlib.h>

#include "../include/pos_scores_getter.h"

Residue NewResidue(char aa_, int pos_, int score_)
{
    Residue new_res;
    new_res.aa = aa_;
    new_res.pos = pos_;
    new_res.score = score_;

    return new_res;
}

Residue* GetPosScores(const char* file_name, int* res_qtd)
/* Reads the reference file with the residues, their positions
   and scores and transforms it in a list of residues */
{
    FILE *file = fopen(file_name, "r");
    int n = TOTAL_RESIDUES;
    Residue* residues = malloc(n*sizeof(Residue));

    if (file == NULL) {
        perror("Error opening file.");
        exit(EXIT_FAILURE);
    }

    char file_line[20], aa;
    int i=0, pos, score;

    while (fgets(file_line, 20, file))
    {
        if (sscanf(file_line, "%c%d %d", &aa, &pos, &score))
        {
            if (i >= n)
            {
                n *= 2;
                Residue* temp = realloc(residues, n*sizeof(Residue));

                if (!temp)
                {
                    perror("Error in realocation!");
                    free(residues); // Libera o bloco original se a realocação falhar
                    exit(EXIT_FAILURE);
                }
                
                residues = temp;
            }
            
            Residue res = NewResidue(aa, pos, score);
            residues[i] = res;
            i++;
        }
    }
    
    fclose(file);
    *res_qtd = i;

    return residues;
}

void PrintRes(Residue* res, int size)
{
    for (int i = 0; i < size+1; i++)
    {
        printf("aa = %c, pos = %d, score = %d\n", res[i].aa, res[i].pos, res[i].score);
    }
    
}