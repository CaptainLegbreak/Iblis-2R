struct TT_ExecContextRec_140A0D300
{
    char pad0[0x228];
    int* pValues;   // 0x228
};

typedef long FT_Long;
FT_Long sub_0000000140A0D300(TT_ExecContextRec_140A0D300* exc);   // 0x0000000140A0D300

// 0x0000000140A0D4A0
long sub_0000000140A0D4A0(TT_ExecContextRec_140A0D300* pFace, unsigned int nIndex)
{
    int nScale = sub_0000000140A0D300(pFace);
    long long nProduct = (long long)pFace->pValues[nIndex] * (long long)nScale;
    nProduct += 0x8000L - (nProduct < 0);
    return (long)(nProduct >> 16);
}
