struct Big_140358BA0
{
    char data[0x2838];
};

struct Second_140358BA0
{
    char data[1];
};

struct Pair_140358BA0
{
    void* pFirst;                           // 0x00
    Second_140358BA0 tSecond;               // 0x08
};

void sub_0000000140358C10(Second_140358BA0* pSecond, Big_140358BA0 tValue);   // 0x0000000140358C10

// Piecewise pair constructor: the first member is the pointer from the first tuple, the second is built from a by-value copy of the 0x2838-byte value in the second tuple.
// 0x0000000140358BA0
Pair_140358BA0* sub_0000000140358BA0(Pair_140358BA0* pPair, int nTag1, int nTag2, void*** ppFirst, Big_140358BA0** ppSecond)
{
    pPair->pFirst = **ppFirst;
    sub_0000000140358C10(&pPair->tSecond, **ppSecond);
    return pPair;
}
