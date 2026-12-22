#include <cstring>

struct Key_140B3D0A0
{
    unsigned long long nLow;                         // +0x00
    unsigned long long nHigh;                        // +0x08
};

struct Entry_140B3D0A0
{
    Key_140B3D0A0 tKey;                              // +0x00
    unsigned int nSize;                              // +0x10
    char aUnk14[4];
    unsigned char* pData;                            // +0x18
    unsigned char* pReceived;                        // +0x20
};

struct Table_140B3D0A0
{
    void* pUnk00;
    unsigned int* pBuckets;                          // +0x08
    Entry_140B3D0A0* pEntries;                       // +0x10
    unsigned int* pNext;                             // +0x18
    char aUnk20[0x08];
    int nBucketCount;                                // +0x28
};


static inline unsigned int FindIndex(Table_140B3D0A0* pTable, const Key_140B3D0A0* pKey)
{
    if (!pTable->pBuckets)
        return 0xFFFFFFFF;
    unsigned int nIndex = pTable->pBuckets[(unsigned int)pKey->nLow & (unsigned long long)(unsigned int)(pTable->nBucketCount - 1)];
    while (nIndex != 0xFFFFFFFF)
    {
        const Entry_140B3D0A0* pEntry = &pTable->pEntries[nIndex];
        if (memcmp(&pEntry->tKey, pKey, sizeof(Key_140B3D0A0)) == 0)
            return nIndex;
        nIndex = pTable->pNext[nIndex];
    }
    return 0xFFFFFFFF;
}

static __forceinline void MarkReceived(unsigned char* pBits, unsigned long long nFirst, unsigned long long nLast, unsigned int nSize)
{
    if (nSize < 8)
    {
        for (unsigned long long i = nFirst; i < nLast; ++i)
            pBits[i >> 3] |= 0x80 >> (i & 7);
        return;
    }
    unsigned long long nFirstByte = nFirst >> 3;
    unsigned long long nLastByte = nLast >> 3;
    pBits[nFirstByte] |= 0xFF >> (nFirst & 7);
    memset(pBits + nFirstByte + 1, 0xFF, nLastByte - nFirstByte - 1);
    if (nLast & 7)
        pBits[nLastByte] |= 0xFF << (8 - (nLast & 7));
}

// Copies a range into the keyed buffer and marks its bytes as received: 6 when the key is absent, 3 when the
// range runs past the buffer, otherwise 0.
// 0x0000000140B3D0A0
unsigned char sub_0000000140B3D0A0(Table_140B3D0A0* pTable, const Key_140B3D0A0* pKey, const void* pSrc, unsigned long long nOffset, unsigned int nSize)
{
    unsigned int nIndex = FindIndex(pTable, pKey);
    Entry_140B3D0A0* pEntry = nIndex != 0xFFFFFFFF ? &pTable->pEntries[nIndex] : nullptr;
    if (!pEntry)
        return 6;
    if (nSize)
    {
        if (nOffset + nSize > pEntry->nSize)
            return 3;
        memcpy(pEntry->pData + nOffset, pSrc, nSize);
        MarkReceived(pEntry->pReceived, nOffset, nOffset + nSize, nSize);
    }
    return 0;
}
