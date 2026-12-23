extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)

void sub_0000000140203970(char* pBuffer, int nMin, int nMax);   // 0x0000000140203970
void sub_0000000140209810(void* pSource, void* pItem, void* pExtra, void* pOwner, int* pMin, int* pMax, void* pStats, int nIndex);   // 0x0000000140209810
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

// Works out a value range for the item and writes it ("min-max") into the string.
// 0x0000000140209A40
void sub_0000000140209A40(void* pSource, void* pOwner, void* pStats, void* pItem, int nIndex, void* pString, void* pUnused, void* pExtra)
{
    if (!pStats)
        return;
    if (!pItem)
        return;
    int nMin = 0;
    int nMax = 0;
    sub_0000000140209810(pSource, pItem, &pExtra, pOwner, &nMin, &nMax, pStats, nIndex);
    char szText[32];
    int nHigh = nMin + 1;
    if (nMin < nMax)
        nHigh = nMax;
    sub_0000000140203970(szText, nMin, nHigh);
    unsigned long long nLength = 0;
    if (szText[0])
        nLength = strlen(szText);
    ((String_140035890*)pString)->assign(szText, nLength);
}
