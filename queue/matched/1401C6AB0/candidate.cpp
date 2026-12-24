extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)

void sub_00000001401C0B90(char* pBuffer, int nMin, int nMax);   // 0x00000001401C0B90
void sub_00000001401C6880(void* pSource, void* pItem, void* pExtra, void* pOwner, int* pMin, int* pMax, void* pStats, int nIndex);   // 0x00000001401C6880
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// Works out a value range for the item and writes it ("min-max") into the string.
// 0x00000001401C6AB0
void sub_00000001401C6AB0(void* pSource, void* pOwner, void* pStats, void* pItem, int nIndex, void* pString, void* pUnused, void* pExtra)
{
    if (!pStats)
        return;
    if (!pItem)
        return;
    int nMin = 0;
    int nMax = 0;
    sub_00000001401C6880(pSource, pItem, &pExtra, pOwner, &nMin, &nMax, pStats, nIndex);
    char szText[32];
    int nHigh = nMin + 1;
    if (nMin < nMax)
        nHigh = nMax;
    sub_00000001401C0B90(szText, nMin, nHigh);
    unsigned long long nLength = 0;
    if (szText[0])
        nLength = strlen(szText);
    ((String_1400357E0*)pString)->assign(szText, nLength);
}
