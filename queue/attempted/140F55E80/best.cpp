// A strided view: element i is at pData + i * nStride.
struct Strided_140F55E80
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

// Bytes kept inline while the size word is not negative, else behind a pointer; the low 30 bits are the size.
struct Bytes_140F55E80
{
    char a00[0x10];
    union
    {
        int nSizeAndFlags;                  // 0x10
        struct
        {
            unsigned int nSize : 30;
            unsigned int nFlags : 2;
        };
    };
    char a14[0x0C];
    union
    {
        signed char aInline[8];             // 0x20
        signed char* pHeap;                 // 0x20
    };

    signed char* Data() { return nSizeAndFlags < 0 ? pHeap : aInline; }
    unsigned int Size() const { return nSize; }
};

struct Range_140F55E80
{
    unsigned int nStart;
    unsigned int nCount;
};

struct Table_140F55E80
{
    char a00[0x18];
    Bytes_140F55E80* pBytes;                // 0x18
    char a20[0x20];
    Range_140F55E80* pRanges;               // 0x40
    unsigned int nRanges;                   // 0x48
};

// For each (range, offset) key in the source, writes the byte at that place (or the terminating byte when the offset
// is out of range) to the destination as an int.
// 0x0000000140F55E80
bool sub_0000000140F55E80(Table_140F55E80* pThis, Strided_140F55E80* pKeys, Strided_140F55E80* pValues)
{
    Bytes_140F55E80* pBytes = pThis->pBytes;
    Range_140F55E80* pRanges = pThis->pRanges;
    unsigned int nRanges = pThis->nRanges;
    if (!pBytes)
        return false;
    signed char* pData = pBytes->Data();
    unsigned int nSize = pBytes->Size();
    if (!pData || !pRanges || !nRanges)
        return false;
    for (unsigned int i = 0; i < pValues->nCount; ++i)
    {
        unsigned int* pKey = (unsigned int*)(pKeys->pData + i * pKeys->nStride);
        unsigned int nLast = nRanges - 1;
        unsigned int nRange = nLast >= pKey[0] ? pKey[0] : nLast;
        unsigned int nOffset = pKey[1];
        Range_140F55E80* pRange = &pRanges[nRange];
        unsigned int nIndex = nOffset < pRange->nCount ? pRange->nStart + nOffset : nSize;
        *(int*)(pValues->pData + i * pValues->nStride) = pData[nIndex];
    }
    return true;
}
