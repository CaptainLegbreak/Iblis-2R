struct Pair_140A0D710 { int nFirst; int nSecond; };
struct Table_140A0D710 { void* p00; void* p08; Pair_140A0D710* pPairs; /*0x10*/ };
struct Source_140A0D710
{
    unsigned char pad000[0x1CE];
    short nFirst;                     // 0x1CE
    short nSecond;                    // 0x1D0
    unsigned char pad1D2[0x318 - 0x1D2];
    int nLevel;                       // 0x318
};

typedef signed long FT_Long;
FT_Long sub_00000001409D57E0(FT_Long a_, FT_Long b_, FT_Long c_);   // 0x00000001409D57E0

// 0x0000000140A0D710
void sub_0000000140A0D710(Source_140A0D710* pSource, Table_140A0D710* pTable, unsigned short nIndex, int nBase)
{
    int nAmount = pSource->nFirst;
    if (nAmount)
        pTable->pPairs[nIndex].nFirst += sub_00000001409D57E0(nBase, nAmount, pSource->nLevel);
    nAmount = pSource->nSecond;
    if (nAmount)
        pTable->pPairs[nIndex].nSecond += sub_00000001409D57E0(nBase, nAmount, pSource->nLevel);
}
