#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/pair_scores_getter.h"

PairMatch* AddPairMatch(char symbol, int position, int score)
{
    PairMatch* match = malloc(sizeof(PairMatch));
    match->aa2 = symbol;
    match->pos2 = position;
    match->score = score;
    return match;
}

Anchor* AddAnchor(char symbol, int position)
{
    Anchor* anchor = malloc(sizeof(Anchor));
    anchor->aa1 = symbol;
    anchor->pos1 = position;
    anchor->matches = malloc(CAPACITY*sizeof(PairMatch*));
    anchor->num_matches = 0;
    anchor->current_capacity = CAPACITY;
    return anchor;
}

void AddMatch(Anchor* anchor, PairMatch* new_pair_match)
// Adds a new pair match to the anchor's matches array
{
    if (anchor->num_matches >= anchor->current_capacity)
    {
        anchor->current_capacity *= 2;
        anchor->matches = realloc(anchor->matches, anchor->current_capacity*(sizeof(PairMatch*)));
    }
    
    anchor->matches[anchor->num_matches++] = new_pair_match;
}

void FreeAnchor(Anchor* anchor) 
// Deallocate the memory from an anchor and its matches
{
    for (int i = 0; i < anchor->num_matches; i++)
        free(anchor->matches[i]);
    free(anchor->matches);
    free(anchor);
}

void FreeAllAnchors(Anchor** anchors, int count) 
// Deallocate all the anchors and their matches
{
    for (int i = 0; i < count; i++) FreeAnchor(anchors[i]);
    free(anchors);
}

Anchor** GetPairsScores(const char* file_name, int* anchors_qtd)
/* Reads the reference file with the pairs and their scores 
   and transforms it in a list os anchors */
{
    FILE *file = fopen(file_name, "r");
    int n = TOTAL_ANCHORS;
    Anchor** pairs = malloc(n*sizeof(Anchor*));

    char file_line[30], aa1, aa2, buffer[5], current_aa1[5]="";
    int i=0, pos_aa1, pos_aa2, score;

    if (file == NULL) {
        perror("Error opening file.");
        exit(EXIT_FAILURE);
    }

    while (fgets(file_line, 30, file))
    {
        if (sscanf(file_line, "%c%d %c%d %d", &aa1, &pos_aa1, &aa2, &pos_aa2, &score))
        {
            PairMatch* new_pair = AddPairMatch(aa2, pos_aa2, score);
            
            // Add the anchor to the buffer
            sprintf(buffer, "%c%d", aa1, pos_aa1);

            // Check if the anchor already exists
            if (strcmp(current_aa1, buffer) != 0)
            {
                if (i >= n)
                {
                    n *= 2;
                    Anchor** temp = realloc(pairs, n*sizeof(Anchor*));

                    if (!temp)
                    {
                        perror("Error in realocation!");
                        free(pairs); // Libera o bloco original se a realocação falhar
                        exit(EXIT_FAILURE);
                    }
                    
                    pairs = temp;
                }
                
                pairs[i] = AddAnchor(aa1, pos_aa1);
                strcpy(current_aa1, buffer);
                i++;
            }

            AddMatch(pairs[i-1], new_pair);                       
        }
        else
            fprintf(stderr, "Warning: Could not read varibles in line '%s'.", file_line);
    }

    fclose(file);
    
    *anchors_qtd = i;

    return pairs;
}