typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs it stands in for the allocation hook, with the hook's arguments
typedef void* (*Realloc_0000000141041C90)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000141041C90 g_0000000141DE7260;   // 0x0000000141DE7260
void* sub_00000001407E2E00(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2E00
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void FreeMemory_1407EE740(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}
__forceinline void* AllocMemory_1407EE740(unsigned long long nSize)
{
    if (!nSize)
        return nullptr;
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, 8, 0);
    return sub_00000001407E2F70(nSize, 8, 0);
}
__forceinline void* ReallocMemory_1407EE740(void* pMemory, unsigned long long nSize)
{
    if (g_0000000141DE7260)
        return g_0000000141DE7260(pMemory, nSize, 8, 0);
    return sub_00000001407E2E00(pMemory, nSize, 8, 0);
}
__forceinline void CopyBytes_1407EE740(void* pTo, const void* pFrom, unsigned int nCount)
{
    unsigned char* pDest = (unsigned char*)pTo;
    const unsigned char* pSource = (const unsigned char*)pFrom;
    unsigned long long nSize = (unsigned long long)nCount * 0x4;
    for (unsigned long long i = 0; i < nSize; ++i)
        pDest[i] = pSource[i];
}

// A growable array that keeps its first 3 elements inside itself.
struct SmallArray_1407EFFF0
{
    struct Element
    {
        unsigned char aData[0x4];
    };
    struct Heap
    {
        Element* pElements;                 // 0x08
        unsigned int nCapacity;             // 0x10
    };

    unsigned int nCountAndFlag;             // 0x00: the top bit is set while the elements are on the heap
    union
    {
        Heap tHeap;                         // 0x08
        unsigned char aInline[3 * sizeof(Element) + 3];
    };

    __forceinline Element* Inline() { return (Element*)(((unsigned long long)aInline + 3) & ~3ull); }
    __forceinline bool IsHeap() const { return (nCountAndFlag & 0x80000000) != 0; }
    __forceinline unsigned int Count() const { return nCountAndFlag & 0x7FFFFFFF; }
    __forceinline Element* Elements() { return (nCountAndFlag & 0x80000000) ? tHeap.pElements : Inline(); }

    bool sub_00000001407EFFF0(unsigned int nNew);   // 0x00000001407EFFF0

    __forceinline unsigned int Capacity() const { return (nCountAndFlag & 0x80000000) ? tHeap.nCapacity : 3; }
    __forceinline void SetCount(unsigned int n) { nCountAndFlag = (nCountAndFlag & 0x80000000) | n; }
    __forceinline bool Reserve(unsigned int n)
    {
        bool bHeap = IsHeap();
        unsigned int nCapacity = 3;
        if (bHeap)
            nCapacity = tHeap.nCapacity;
        unsigned int nNew;
        if (nCapacity == 0)
            nNew = n;
        else
        {
            if (n <= nCapacity)
                return true;
            if (n <= 3 && !bHeap)
                return true;
            if (!n)
                nNew = n + 8;
            else
            {
                nNew = n + 8 + n / 2;
                if (nNew < n)
                    return false;
            }
        }
        return sub_00000001407EFFF0(nNew);
    }
    __forceinline void Resize(unsigned int n)
    {
        unsigned int nOld = Count();
        if (n <= nOld || Reserve(n))
            SetCount(n);
        for (unsigned int i = nOld; i < n; ++i)
            *(unsigned int*)&Elements()[i] = 0;
    }
};

#include <intrin.h>

__forceinline unsigned int PopCount_1407FDE70(unsigned int n)
{
    n = (n & 0x55555555) + ((n >> 1) & 0x55555555);
    n = (n & 0x33333333) + ((n >> 2) & 0x33333333);
    n = (n & 0x0F0F0F0F) + ((n >> 4) & 0x0F0F0F0F);
    n += n >> 8;
    n += n >> 16;
    return (unsigned char)n;
}
__forceinline unsigned int LowestBit_1407FDE70(unsigned int n)
{
    unsigned long nIndex;
    if (_BitScanForward(&nIndex, n))
        return nIndex;
    return 32;
}
__forceinline unsigned int LeadingZeros_1407FDE70(unsigned int n)
{
    unsigned long nIndex;
    if (_BitScanReverse(&nIndex, n))
        return 31 - nIndex;
    return 32;
}

// A bit set over 32-bit words that counts its set bits and keeps the range of bits that may be set.
struct BitSet_1407FDE70
{
    int nBitCount;                          // 0x00
    unsigned int nRange;                    // 0x04: the first bit in the low half, the last in the high half
    SmallArray_1407EFFF0 tWords;            // 0x08

    void sub_00000001407FDE70(unsigned int nIndex, unsigned int nWord);
};

// Stores a whole word of the set, growing the word array as needed, and updates the bit count and the bit range.
// 0x00000001407FDE70
void BitSet_1407FDE70::sub_00000001407FDE70(unsigned int nIndex, unsigned int nWord)
{
    if (nIndex >= tWords.Count())
        tWords.Resize(nIndex + 1);
    unsigned int nOld = *(unsigned int*)&tWords.Elements()[nIndex];
    int nOldBits = PopCount_1407FDE70(nOld);
    int nDelta = PopCount_1407FDE70(nWord) - nOldBits;
    *(unsigned int*)&tWords.Elements()[nIndex] = nWord;
    nBitCount += nDelta;
    unsigned int nFirstBit = nRange & 0xFFFF;
    unsigned int nLastBit = nRange >> 16;
    unsigned int nBase = nIndex * 32;
    if (nFirstBit >= nBase)
    {
        unsigned int nBit = LowestBit_1407FDE70(nWord);
        if (nBit != 32)
            nFirstBit = nBase + nBit;
    }
    if (nLastBit < nBase + 32)
    {
        unsigned int nZeros = LeadingZeros_1407FDE70(nWord);
        if (nZeros != 32)
            nLastBit = nBase + 31 - nZeros;
    }
    nRange = (nLastBit << 16) | nFirstBit;
}
