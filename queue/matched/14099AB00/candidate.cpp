struct Pair_14099AB00 { int nFirst; int nSecond; };
struct Table_14099AB00 { void* p00; void* p08; Pair_14099AB00* pPairs; /*0x10*/ };
struct Source_14099AB00
{
    unsigned char pad000[0x1CE];
    short nFirst;                     // 0x1CE
    short nSecond;                    // 0x1D0
    unsigned char pad1D2[0x318 - 0x1D2];
    int nLevel;                       // 0x318
};

typedef signed long FT_Long;
FT_Long sub_0000000140962BD0(FT_Long a_, FT_Long b_, FT_Long c_);   // 0x0000000140962BD0

// 0x000000014099AB00
void sub_000000014099AB00(Source_14099AB00* pSource, Table_14099AB00* pTable, unsigned short nIndex, int nBase)
{
    int nAmount = pSource->nFirst;
    if (nAmount)
        pTable->pPairs[nIndex].nFirst += sub_0000000140962BD0(nBase, nAmount, pSource->nLevel);
    nAmount = pSource->nSecond;
    if (nAmount)
        pTable->pPairs[nIndex].nSecond += sub_0000000140962BD0(nBase, nAmount, pSource->nLevel);
}
