struct Big_14030D980
{
    char data[0x2838];
};

struct Second_14030D980
{
    char data[1];
};

struct Pair_14030D980
{
    void* pFirst;                           // 0x00
    Second_14030D980 tSecond;               // 0x08
};

void sub_000000014030D9F0(Second_14030D980* pSecond, Big_14030D980 tValue);   // 0x000000014030D9F0

// Piecewise pair constructor: the first member is the pointer from the first tuple, the second is built from a by-value copy of the 0x2838-byte value in the second tuple.
// 0x000000014030D980
Pair_14030D980* sub_000000014030D980(Pair_14030D980* pPair, int nTag1, int nTag2, void*** ppFirst, Big_14030D980** ppSecond)
{
    pPair->pFirst = **ppFirst;
    sub_000000014030D9F0(&pPair->tSecond, **ppSecond);
    return pPair;
}
