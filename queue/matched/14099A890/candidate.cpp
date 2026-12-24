struct TT_ExecContextRec_14099A6F0
{
    char pad0[0x228];
    int* pValues;   // 0x228
};

typedef long FT_Long;
FT_Long sub_000000014099A6F0(TT_ExecContextRec_14099A6F0* exc);   // 0x000000014099A6F0

// 0x000000014099A890
long sub_000000014099A890(TT_ExecContextRec_14099A6F0* pFace, unsigned int nIndex)
{
    int nScale = sub_000000014099A6F0(pFace);
    long long nProduct = (long long)pFace->pValues[nIndex] * (long long)nScale;
    nProduct += 0x8000L - (nProduct < 0);
    return (long)(nProduct >> 16);
}
