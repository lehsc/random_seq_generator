#if !defined(POS_SCORES_GETTER)
#define POS_SCORES_GETTER

#define TOTAL_RESIDUES 100

typedef struct Residue
{
  char aa; // symbol of the amino acid
  int pos, score; // pos = position of the amino acid
} Residue;

Residue* GetPosScores(const char* file_name, int* res_qtd);
void PrintRes(Residue* res, int size);

#endif
