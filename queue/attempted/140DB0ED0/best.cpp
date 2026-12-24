extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

// The two-level symbol counter of sub_0000000140DB0E30, with the fields its initialiser sets.
union Coarse_140DB0E30
{
    unsigned short aWords[16];
    unsigned int aPairs[8];
};
struct Counter_140DB0E30
{
    Coarse_140DB0E30 tCoarse;                   // 0x00 (aWords[15] is the overflow counter)
    char aUnk20[0x4];
    unsigned short nLimit;                      // 0x24
    unsigned char nShift;                       // 0x26
    char aUnk27[0x2C - 0x27];
    unsigned short nSymbols;                    // 0x2C
    char aUnk2E[0x30 - 0x2E];
    unsigned short* pSecond;                    // 0x30
    void* p38;                                  // 0x38
    unsigned short aCounts[1];                  // 0x40
};

void sub_0000000140DB0D70(Counter_140DB0E30* pCounter, unsigned int nCount);   // 0x0000000140DB0D70
void sub_0000000140DB0E30(Counter_140DB0E30* pCounter, unsigned int nIndex, int nDelta);   // 0x0000000140DB0E30

// Builds a counter for nSymbols symbols in pMemory: clears it, sets up both count arrays, then seeds bucket 0.
// 0x0000000140DB0ED0
Counter_140DB0E30* sub_0000000140DB0ED0(Counter_140DB0E30* pCounter, void* pUnused1, void* pUnused2, unsigned int nSymbols)
{
    if (pCounter)
    {
        unsigned int nPadded = (nSymbols + 5) & ~3u;
        memset(pCounter, 0, (nPadded * 4) + 0x40ull);
        pCounter->p38 = nullptr;
        pCounter->nSymbols = (unsigned short)nSymbols;
        pCounter->pSecond = (unsigned short*)((char*)pCounter->aCounts + nPadded * 2);
        sub_0000000140DB0D70(pCounter, nSymbols + 1);
        sub_0000000140DB0E30(pCounter, 0, 0x30003);
    }
    return pCounter;
}
