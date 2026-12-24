int sub_00000001401CFEF0(char* pBuffer, const char* pFormat, ...);   // 0x00000001401CFEF0

// Writes a value range: a single number when both ends agree, "min-max" below 10000, otherwise with the large ends
// rounded to thousands and marked K.
// 0x00000001401C0B90
void sub_00000001401C0B90(char* pBuffer, int nMin, int nMax)
{
    if (nMin == nMax)
    {
        sub_00000001401CFEF0(pBuffer, "%d", nMin);
        return;
    }
    if (nMin < 10000 && nMax < 10000)
    {
        sub_00000001401CFEF0(pBuffer, "%d-%d", nMin, nMax);
        return;
    }
    const int nMaxK = (nMax + 500) / 1000;
    const int nMinShown = nMin >= 10000 ? (nMin + 500) / 1000 : nMin;
    sub_00000001401CFEF0(pBuffer, nMin < 10000 ? "%s%d-%dK" : "%s%dK-%dK", "", nMinShown, nMaxK);
}
