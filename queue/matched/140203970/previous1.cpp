int sub_0000000140212F60(char* pBuffer, const char* pFormat, ...);   // 0x0000000140212F60

extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

// Writes a value range: a single number when both ends agree, "min-max" below 10000, otherwise with the large ends
// rounded to thousands and marked K.
// 0x0000000140203970
void sub_0000000140203970(char* pBuffer, int nMin, int nMax)
{
    if (nMin == nMax)
    {
        sub_0000000140212F60(pBuffer, "%d", nMin);
        return;
    }
    if (nMin < 10000 && nMax < 10000)
    {
        sub_0000000140212F60(pBuffer, "%d-%d", nMin, nMax);
        return;
    }
    const int nMaxK = (nMax + 500) / 1000;
    const int nMinShown = nMin >= 10000 ? (nMin + 500) / 1000 : nMin;
    sub_0000000140212F60(pBuffer, nMin < 10000 ? "%s%d-%dK" : "%s%dK-%dK", g_00000001415F6C40, nMinShown, nMaxK);
}
