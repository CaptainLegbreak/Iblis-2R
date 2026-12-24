struct TT_ExecContextRec_14099A6F0
{
    char _pad000[0x1A0];
    unsigned short nScale;          // 0x1A0
};

typedef long FT_Long;
FT_Long sub_000000014099A6F0(TT_ExecContextRec_14099A6F0* exc);   // 0x000000014099A6F0

// 0x000000014099A840
long long sub_000000014099A840(TT_ExecContextRec_14099A6F0* pObject)
{
    int nValue = sub_000000014099A6F0(pObject);
    long long nProduct = (long long)pObject->nScale * nValue;
    return (nProduct - (long long)((unsigned long long)nProduct >> 63) + 0x8000) >> 16;
}
