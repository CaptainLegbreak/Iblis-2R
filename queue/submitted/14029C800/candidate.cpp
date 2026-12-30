#include "D2Assert.h"

// What a player has found: three sets of entries, written one after another behind a header.
struct Value12_14029DB30
{
    unsigned int n0;                        // 0x00
    unsigned char n4;                       // 0x04
    unsigned short n6;                      // 0x06
    unsigned int n8;                        // 0x08
};
struct Node_140237D90
{
    Node_140237D90* pNext;                  // 0x00
    unsigned int nKey;                      // 0x08
    Value12_14029DB30 tValue;               // 0x0C
};
struct Iterator_140237D90
{
    Node_140237D90* pNode;                  // 0x00
    Node_140237D90** ppBucket;              // 0x08
    Node_140237D90** ppEnd;                 // 0x10

    Iterator_140237D90(Node_140237D90* p, Node_140237D90** b, Node_140237D90** e) : pNode(p), ppBucket(b), ppEnd(e) {}
    void NextBucket()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_140237D90& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            NextBucket();
        return *this;
    }
    bool operator!=(const Iterator_140237D90& t) const { return pNode != t.pNode; }
    const Value12_14029DB30& operator*() const { return pNode->tValue; }
};
struct HashSet_14029DB30
{
    unsigned long long nBucketCount;        // 0x00
    Node_140237D90** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    unsigned long long size() const { return nSize; }
    Iterator_140237D90 end() const { return Iterator_140237D90(nullptr, ppBuckets + nBucketCount, ppBuckets + nBucketCount); }
    Iterator_140237D90 begin() const
    {
        if (ppBuckets)
        {
            Iterator_140237D90 it(*ppBuckets, ppBuckets, ppBuckets + nBucketCount);
            if (!it.pNode)
                it.NextBucket();
            return it;
        }
        return end();
    }
};
struct Sets_140237D90
{
    HashSet_14029DB30 aSets[3];             // 0x00
};
struct Array3_14029C800
{
    const HashSet_14029DB30* a[3];
    const HashSet_14029DB30* const* begin() const { return a; }
    const HashSet_14029DB30* const* end() const { return a + 3; }
};
struct Entry_14029C770;
bool sub_000000014029C770(Entry_14029C770* pEntry);   // 0x000000014029C770

#pragma pack(push, 1)
struct Header_14029C800
{
    unsigned int nMagic;                    // 0x00
    unsigned char nVersion;                 // 0x04
    unsigned char n05;                      // 0x05
    unsigned short nFirst;                  // 0x06
    unsigned short nSecond;                 // 0x08
    unsigned short nThird;                  // 0x0A
    unsigned long long nUnused;             // 0x0C
};
#pragma pack(pop)
struct BitWriter_14075C470
{
    unsigned char* pCurrent;                // 0x00, the byte being filled
    unsigned long long nCapacityBits;       // 0x08
    long long nBytePos;                     // 0x10
    long long nBitPos;                      // 0x18
    int bFull;                              // 0x20

    unsigned long long GetBytesUsed() const
    {
        unsigned long long nBytes = nBytePos;
        if (nBitPos)
            ++nBytes;
        return nBytes;
    }
};
void BITMANIP_Write(BitWriter_14075C470* pWriter, int nValue, unsigned long long nBits);   // 0x000000014075C470
// iblis: differs the pointer goes in rcx either way; its definition wraps it in a class for its own registers

// Writes the three sets behind a header, and moves the caller's place past them; false when they don't fit or an entry is bad.
// 0x000000014029C800
bool sub_000000014029C800(const Sets_140237D90* pSets, unsigned char** ppData, unsigned char* pEnd)
{
    unsigned char* pData = *ppData;
    Header_14029C800 tHeader = {};
    tHeader.nMagic = 0xC0EAEDC0;
    tHeader.nVersion = 1;
    tHeader.nFirst = (unsigned short)pSets->aSets[0].size();
    tHeader.nSecond = (unsigned short)pSets->aSets[1].size();
    tHeader.nThird = (unsigned short)pSets->aSets[2].size();
    if ((unsigned long long)(pEnd - pData) < sizeof(tHeader))
        return false;
    const Array3_14029C800 aSets = { {&pSets->aSets[0], &pSets->aSets[1], &pSets->aSets[2]} };
    for (const HashSet_14029DB30* pSet : aSets)
    {
        for (const Value12_14029DB30& tEntry : *pSet)
        {
            if (!sub_000000014029C770((Entry_14029C770*)&tEntry))
                return false;
        }
    }
    *(Header_14029C800*)pData = tHeader;
    pData += sizeof(tHeader);
    {
        BitWriter_14075C470 tWriter;
        tWriter.pCurrent = pData;
        tWriter.nCapacityBits = (unsigned long long)(pEnd - pData) * 8;
        tWriter.nBytePos = 0;
        tWriter.nBitPos = 0;
        tWriter.bFull = 0;
        for (const HashSet_14029DB30* pSet : aSets)
        {
            for (const Value12_14029DB30& tEntry : *pSet)
            {
                BITMANIP_Write(&tWriter, tEntry.n0, 32);
                BITMANIP_Write(&tWriter, tEntry.n4 != 2 && !tEntry.n6 ? 0x6A5D : tEntry.n6, 16);
                BITMANIP_Write(&tWriter, tEntry.n8, 32);
            }
        }
        *ppData = pData + tWriter.GetBytesUsed();
    }
    return true;
}
