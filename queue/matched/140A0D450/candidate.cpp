struct TT_ExecContextRec_140A0D300
{
    char _pad000[0x1A0];
    unsigned short nScale;          // 0x1A0
};

typedef long FT_Long;
FT_Long sub_0000000140A0D300(TT_ExecContextRec_140A0D300* exc);   // 0x0000000140A0D300

// 0x0000000140A0D450
long long sub_0000000140A0D450(TT_ExecContextRec_140A0D300* pObject)
{
    int nValue = sub_0000000140A0D300(pObject);
    long long nProduct = (long long)pObject->nScale * nValue;
    return (nProduct - (long long)((unsigned long long)nProduct >> 63) + 0x8000) >> 16;
}
