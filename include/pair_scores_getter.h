#if !defined(PAIRS_SCORES_GETTER)
#define PAIRS_SCORES_GETTER

#define CAPACITY 10
#define TOTAL_ANCHORS 50

typedef struct PairMatch
// Represents a possible pairing with an anchor amino acid
{
  char aa2; // symbol of the second amino acid
  int pos2, score; // pos2 = position of the second amino acid
} PairMatch;

typedef struct Anchor
/* Structure to represent an anchor amino acid at a fixed position.
   Used to check matching pairs in the sequence
*/
{
    char aa1; // symbol of the first amino acid
    int pos1; // position of the first amino acid
    int num_matches, current_capacity;
    PairMatch **matches; // list of possible matches for this anchor
} Anchor;

Anchor* AddAnchor(char symbol, int position);
void AddMatch(Anchor* anchor, PairMatch* new_pair_match);
void FreeAnchor(Anchor* anchor);
void FreeAllAnchors(Anchor** anchors, int count);
Anchor** GetPairsScores(const char* file_name, int* anchors_qtd);

#endif
