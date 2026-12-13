void sub_0000000140064590(unsigned long long* pValue);   // 0x0000000140064590

// 0x0000000140063E50
unsigned long long* sub_0000000140063E50(unsigned long long* pOut)
{
    unsigned long long nValue = 0xEE;
    sub_0000000140064590(&nValue);
    unsigned long long n = nValue ^ 0xF3A036E3F1D846B2ull;
    n = (n >> 1) | (n << 63);
    n -= 0x2DBBBD872AB2BCECull;
    n ^= 0x092A056720B323C1ull;
    n = (n >> 27) | (n << 37);
    *pOut = n;
    return pOut;
}
