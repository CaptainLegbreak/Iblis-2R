extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);
#pragma intrinsic(memcmp)

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther); // 0x0000000140088E90
};

static __forceinline int Compare_140089080(const String_140088E90& a, const String_140088E90& b)
{
    unsigned long long nLength = b.nSize < a.nSize ? b.nSize : a.nSize;
    if (nLength)
    {
        int nResult = memcmp(a.pData, b.pData, nLength);
        if (nResult)
            return nResult;
    }
    return (int)(a.nSize - b.nSize);
}

static __forceinline bool Less_140089080(const String_140088E90& a, const String_140088E90& b)
{
    return Compare_140089080(a, b) < 0;
}

// Heap sift: moves the hole down to a leaf along the larger children, then pushes the value back up.
// 0x0000000140089080
void sub_0000000140089080(String_140088E90* pFirst, long long nHole, long long nBottom, String_140088E90* pValue)
{
    const long long nTop = nHole;
    long long nIndex = 2 * nHole + 2;
    for (; nIndex < nBottom; nIndex = 2 * nIndex + 2)
    {
        if (Less_140089080(pFirst[nIndex], pFirst[nIndex - 1]))
            --nIndex;
        pFirst[nHole].MoveFrom(pFirst[nIndex]);
        nHole = nIndex;
    }
    if (nIndex == nBottom)
    {
        pFirst[nHole].MoveFrom(pFirst[nIndex - 1]);
        nHole = nIndex - 1;
    }
    for (nIndex = (nHole - 1) >> 1; nHole > nTop && Less_140089080(pFirst[nIndex], *pValue); nIndex = (nHole - 1) >> 1)
    {
        pFirst[nHole].MoveFrom(pFirst[nIndex]);
        nHole = nIndex;
    }
    pFirst[nHole].MoveFrom(*pValue);
}
