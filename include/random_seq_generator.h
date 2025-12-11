#if !defined(RAND_SEQ_GEN)
#define RAND_SEQ_GEN

#include "score_calc.h"

#define MAXIT 100000000
#define T_INIT 0.000001
#define T_DECAY 0.999 // chilling factor
#define T_MIN 0.0000000001

typedef struct Seq
{
    char* seq;
    int score;
} Sequence;

void RandomSeqGen(Sequence** seqs, const int n, Residue* residues, 
    Anchor** anchors, int qtd_residues, int qtd_anchors);

Sequence** GenerateSequences(const int num_seq, const int seq_size);

#endif
