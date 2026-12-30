#include <string.h>
#include <algorithm>

struct IndexReader_140ADDBB0
{
    char pad_0000[0x1C];
    unsigned char nOffsetBytes;         // 0x1C
    unsigned char nSizeBytes;           // 0x1D
    unsigned char nKeySize;             // 0x1E
    unsigned char nDigestSize;          // 0x1F
    unsigned int nEntries;              // 0x20
    char pad_0024[8];
    unsigned int nBlockSize;            // 0x2C
    unsigned int nEntrySize;            // 0x30
    unsigned int nEntriesPerBlock;      // 0x34
    int nBlocks;                        // 0x38
    unsigned int nDigestOffset;         // 0x3C
    char pad_0040[8];
    unsigned char* pTail;               // 0x48
    int nLoadedBlock;                   // 0x50
    char pad_0054[4];
    unsigned char* pBlock;              // 0x58

    // The block whose last key is the first one not below the key.
    int FindBlock(const void* pKey, unsigned char nLength) const
    {
        const unsigned int nSize = nKeySize;
        const unsigned int nCompare = std::min<unsigned int>(nSize, nLength);
        int nFirst = 0;
        int nLast = nBlocks;
        while (nFirst != nLast)
        {
            const int nMiddle = (nFirst + nLast) / 2;
            const int nOrder = memcmp(pTail + nKeySize * nMiddle, pKey, nCompare);
            if (nOrder < 0)
                nFirst = nMiddle + 1;
            else if (nOrder > 0)
                nLast = nMiddle;
            else
                return nMiddle;
        }
        return nFirst;
    }
    bool FindEntry(const void* pKey, unsigned char nLength, int nBlock, const unsigned char*& pFound) const
    {
        const unsigned int nLeft = nEntries - nEntriesPerBlock * nBlock;
        const unsigned int nCount = std::min(nEntriesPerBlock, nLeft);
        const unsigned int nSize = nKeySize;
        const unsigned int nCompare = std::min<unsigned int>(nSize, nLength);
        for (unsigned int i = 0; i < nCount; ++i)
        {
            pFound = pBlock + nEntrySize * i;
            if (memcmp(pFound, pKey, nCompare) == 0)
                return true;
        }
        return false;
    }
};
unsigned char sub_0000000140ADDBB0(IndexReader_140ADDBB0* pThis, int nBlock);   // 0x0000000140ADDBB0

// Reads a big-endian number of some bytes.
template <typename T>
inline const unsigned char* ReadNumber(T* pOut, const unsigned char* pFrom, unsigned char nBytes)
{
    *pOut = 0;
    for (signed char i = nBytes - 1; i >= 0; --i)
        *pOut |= (unsigned long long)*pFrom++ << ((unsigned char)i * 8);
    return pFrom;
}

// Looks a key up in a CDN index file: its size and offset, and the whole key when asked for; 6 when it isn't there.
// non-original: `__restrict` on pSize says what link-time code generation knew. Proof that nothing else here overlaps it: the function's
// address is taken nowhere in the image, and its four calls (0x140AC8842, 0x140AC88D0, 0x140AC89BA, 0x140AC89FC) are in 0x140AC87B0, which
// hands on its own pSize. 0x140AC87B0 has one call, 0x140AD04EC in 0x140AD0460, and that passes the address of a 4-byte local of
// 0x140AD0460 ([rsp+40h], `lea` at 0x140AD04C2, the only one). pOffset and pFullKey are 0x140AD0460's own arguments, and the reader and
// the index file's bytes belong to the object it is called on; all of them are older than that local.
// 0x0000000140ADCE80
unsigned char sub_0000000140ADCE80(IndexReader_140ADDBB0* pThis, const void* pKey, unsigned char nLength, unsigned long long* pOffset, unsigned int* __restrict pSize, unsigned char* pFullKey)
{
    const int nBlock = pThis->FindBlock(pKey, nLength);
    if (nBlock < 0 || nBlock == pThis->nBlocks)
        return 6;
    const unsigned char nError = sub_0000000140ADDBB0(pThis, nBlock);
    if (nError)
        return nError;
    const unsigned char* pEntry;
    if (!pThis->FindEntry(pKey, nLength, nBlock, pEntry))
        return 6;
    if (pFullKey)
    {
        const unsigned char nCopy = pThis->nKeySize < 16 ? pThis->nKeySize : 16;
        memcpy(pFullKey, pEntry, nCopy);
        if (nCopy < 16)
            memset(pFullKey + nCopy, 0, 16 - nCopy);
    }
    pEntry += pThis->nKeySize;
    *pSize = 0;
    for (signed char i = pThis->nSizeBytes - 1; i >= 0; --i)
        *pSize |= (unsigned long long)*pEntry++ << ((unsigned char)i * 8);
    *pOffset = 0;
    for (signed char i = pThis->nOffsetBytes - 1; i >= 0; --i)
        *pOffset |= (unsigned long long)*pEntry++ << ((unsigned char)i * 8);
    return 0;
}
