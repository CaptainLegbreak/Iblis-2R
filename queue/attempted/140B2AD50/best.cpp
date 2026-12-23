extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct WordArray_140B2AD50
{
    unsigned int nSize;                     // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned int* pData;                    // 0x08

    void Grow(unsigned int nMore);   // 0x0000000140B2BC00

    __forceinline void Reach(unsigned long long nIndex)
    {
        if (nIndex >= nSize)
        {
            Grow((unsigned int)nIndex - nSize + 1);
            memset(&pData[nSize], 0, (nIndex - nSize + 1) * sizeof(unsigned int));
            nSize = (unsigned int)nIndex + 1;
        }
    }
    __forceinline void Resize(unsigned int nNewSize)
    {
        if (nNewSize > nSize)
            Grow(nNewSize - nSize);
        nSize = nNewSize;
    }
};

// A big number: 32-bit words, lowest first, after a fixed head.
struct Words_140B2AD50
{
    WordArray_140B2AD50 tWords;             // 0x00
    char pad10[8];
    unsigned int nHead;                     // 0x18

    __forceinline bool Has(unsigned int nWord) const { return nHead + nWord < tWords.nSize; }
    __forceinline unsigned int Get(unsigned int nWord) const { return nHead + nWord < tWords.nSize ? tWords.pData[nHead + nWord] : 0; }
    __forceinline void Set(unsigned int nWord, unsigned int nValue)
    {
        tWords.Reach(nHead + nWord);
        tWords.pData[nHead + nWord] = nValue;
    }
    void SetDifference(const Words_140B2AD50& tA, const Words_140B2AD50& tB);
};

// Makes this number the first one less the second.
// 0x0000000140B2AD50
void Words_140B2AD50::SetDifference(const Words_140B2AD50& tA, const Words_140B2AD50& tB)
{
    long long nCarry = 0;
    unsigned int i = 0;
    for (; tA.Has(i) || tB.Has(i); ++i)
    {
        nCarry += (long long)tA.Get(i) - tB.Get(i);
        const unsigned int nAt = nHead + i;
        const unsigned int nWord = (unsigned int)nCarry;
        unsigned long long nHigh = (unsigned long long)nCarry >> 32;
        const unsigned long long nLow = nHigh;
        nHigh |= 0xFFFFFFFF00000000ull;
        nCarry = nLow < 0x80000000ull ? nLow : nHigh;
        tWords.Reach(nAt);
        tWords.pData[nHead + i] = nWord;
    }
    tWords.Resize(nHead + i);
}
