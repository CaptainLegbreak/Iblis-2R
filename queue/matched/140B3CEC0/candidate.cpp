#include <cstring>

struct Key_140B3CEC0
{
    unsigned long long nLow;                         // +0x00
    unsigned long long nHigh;                        // +0x08
};

struct Entry_140B3CEC0
{
    Key_140B3CEC0 tKey;                              // +0x00
    unsigned int nSize;                              // +0x10
    char aUnk14[4];
    unsigned char* pData;                            // +0x18
    const unsigned char* pReceived;                  // +0x20
};

struct Table_140B3CEC0
{
    void* pUnk00;
    unsigned int* pBuckets;                          // +0x08
    Entry_140B3CEC0* pEntries;                       // +0x10
    unsigned int* pNext;                             // +0x18
    char aUnk20[0x08];
    int nBucketCount;                                // +0x28
};

bool sub_0000000140B3C760(const unsigned char* pBits, unsigned long long nFirst, unsigned long long nLast);   // 0x0000000140B3C760

static inline unsigned int FindIndex(Table_140B3CEC0* pTable, const Key_140B3CEC0* pKey)
{
    if (!pTable->pBuckets)
        return 0xFFFFFFFF;
    unsigned int nIndex = pTable->pBuckets[(unsigned int)pKey->nLow & (unsigned long long)(unsigned int)(pTable->nBucketCount - 1)];
    while (nIndex != 0xFFFFFFFF)
    {
        const Entry_140B3CEC0* pEntry = &pTable->pEntries[nIndex];
        if (memcmp(&pEntry->tKey, pKey, sizeof(Key_140B3CEC0)) == 0)
            return nIndex;
        nIndex = pTable->pNext[nIndex];
    }
    return 0xFFFFFFFF;
}

// Copies a range of the keyed buffer out: 6 when the key is absent, 3 when the range runs past the buffer, 7 when not
// every byte of it has arrived yet, otherwise 0.
// 0x0000000140B3CEC0
unsigned char sub_0000000140B3CEC0(Table_140B3CEC0* pTable, const Key_140B3CEC0* pKey, void* pDst, unsigned long long nOffset, unsigned int nSize)
{
    unsigned int nIndex = FindIndex(pTable, pKey);
    Entry_140B3CEC0* pEntry = nIndex != 0xFFFFFFFF ? &pTable->pEntries[nIndex] : nullptr;
    if (!pEntry)
        return 6;
    if (nSize)
    {
        if (nOffset + nSize > pEntry->nSize)
            return 3;
        if (!sub_0000000140B3C760(pEntry->pReceived, nOffset, nOffset + nSize))
            return 7;
        memcpy(pDst, pEntry->pData + nOffset, nSize);
    }
    return 0;
}
