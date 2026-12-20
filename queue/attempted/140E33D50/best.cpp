// Builds the decode tables of a 300-symbol frequency model: the symbol for each slot of a 512-entry lookup
// (cumulative frequencies are out of 32768, 64 per slot), and, when costs are wanted, each symbol's code length in
// 1/16384 bits from a 33-entry log2 table.
#include <intrin.h>

extern const unsigned short g_00000001417AD750[];   // 0x00000001417AD750

struct Model_140E33D50
{
    unsigned short aLookup[0x204];          // 0x000
    unsigned short aCumulative[301];        // 0x408
    char _unk0x662[0x25E];
    int bCosts;                             // 0x8C0
    unsigned int aCosts[300];               // 0x8C4
};

// 0x0000000140E33D50
void sub_0000000140E33D50(Model_140E33D50* pModel)
{
    unsigned long long* pOut = (unsigned long long*)pModel->aLookup;
    unsigned long long nSymbols = 0;
    for (int i = 0; i < 300; ++i)
    {
        unsigned short* pLast = &pModel->aLookup[((unsigned long long)pModel->aCumulative[i + 1] - 1) >> 6];
        do
        {
            *pOut++ = nSymbols;
        } while ((void*)pOut <= (void*)pLast);
        nSymbols += 0x0001000100010001ull;
        pOut = (unsigned long long*)(pLast + 1);
    }

    if (pModel->bCosts)
    {
        for (int i = 0; i < 300; ++i)
        {
            unsigned int nFrequency = pModel->aCumulative[i + 1] - pModel->aCumulative[i];
            unsigned long nBit;
            _BitScanReverse(&nBit, nFrequency);
            unsigned int nNormal = (nFrequency << 15) >> nBit;
            unsigned int nFraction = nNormal & 0x3FF;
            unsigned long long nIndex = nNormal >> 10;
            unsigned int nLow = g_00000001417AD750[nIndex - 32];
            unsigned int nHigh = g_00000001417AD750[nIndex - 31];
            pModel->aCosts[i] = ((15 - nBit) << 14) - (((nHigh - nLow) * nFraction + 0x200) >> 10) - nLow;
        }
    }
}
