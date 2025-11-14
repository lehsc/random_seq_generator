#if !defined(RAND_SEQ_GEN)
#define RAND_SEQ_GEN

#include "score_calc.h"

//#define MAXIT 50
#define T_INIT 0.000001
#define T_DECAY 0.999 // chilling factor
#define T_MIN 0.0000000001

typedef struct RandSeq
{
    char* seq;
    int score;
} RandSeq;

void RandomSeqGen(const char* seq_file, Residue* residues, 
    Anchor** anchors, int qtd_residues, int qtd_anchors);

#endif
