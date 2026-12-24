#include "D2Assert.h"

typedef unsigned char uint8_t;

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot 1 is named here

struct ByteHashNode_97460
{
    ByteHashNode_97460* pNext;                      // +0x00
    unsigned char nKey;                             // +0x08
    int nValue;                                     // +0x0C
};

struct ByteHashTable_97460
{
    unsigned long long nBucketCount;                // +0x00
    ByteHashNode_97460** ppBuckets;                 // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
void sub_0000000140086E10_Rehash(ByteHashTable_97460* pMap, unsigned long long nRequested);   // 0x0000000140086E10

struct D2DataTablesStrc
{
    char unk0x00[0x1470];
    int nCount_1470;                                // 0x1470
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_0000000141D259C0[4];   // 0x0000000141D259C0

inline D2DataTablesStrc* GetDataTables_1403D6C30(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_0000000141D259C0[nVersion].pDataTables;
}

static __forceinline unsigned long long HashKey(unsigned long long nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}

static __forceinline bool RehashIfFull(ByteHashTable_97460* pMap)
{
    if ((float)pMap->nSize / (float)pMap->nBucketCount > pMap->fMaxLoadFactor)
    {
        sub_0000000140086E10_Rehash(pMap, pMap->nBucketCount * 2);
        return true;
    }
    return false;
}

inline ByteHashNode_97460** FindLink(ByteHashNode_97460** ppLink, unsigned char nKey)
{
    ByteHashNode_97460* pNode = *ppLink;
    while (pNode)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
        pNode = *ppLink;
    }
    return ppLink;
}

inline void* AllocateNode_1403D6C30()
{
    return sub_0000000140B3AC60()->Allocate(sizeof(ByteHashNode_97460), 16);
}

inline ByteHashNode_97460* GetNode(ByteHashTable_97460* pMap, const unsigned char* pKey)
{
    if (!pMap->ppBuckets)
        sub_0000000140086E10_Rehash(pMap, pMap->nBucketCount);
    ByteHashNode_97460** ppBucket = &pMap->ppBuckets[HashKey(*pKey) & (pMap->nBucketCount - 1)];
    ByteHashNode_97460** ppLink = FindLink(ppBucket, *pKey);
    if (!*ppLink)
    {
        ByteHashNode_97460* pNode = (ByteHashNode_97460*)AllocateNode_1403D6C30();
        pNode->pNext = *ppBucket;
        pNode->nKey = *pKey;
        pNode->nValue = 0;
        *ppBucket = pNode;
        ++pMap->nSize;
        RehashIfFull(pMap);
        return pNode;
    }
    return *ppLink;
}

struct Change_1403D6C30
{
    unsigned char nKey;     // 0x00
    int nAmount;            // 0x04
    int nMode;              // 0x08  0 add, 1 set to the maximum, 2 set to the minimum
};

// Applies a change to the value kept for a key below the version's limit: adds the amount (or takes it as is when
// the value sits at either extreme), or pins the value to the largest or smallest int.
// 0x00000001403D6C30
void sub_00000001403D6C30(uint8_t nVersion, const Change_1403D6C30* pChange, ByteHashTable_97460* pMap)
{
    if (pChange->nKey >= GetDataTables_1403D6C30(nVersion)->nCount_1470)
        return;

    ByteHashNode_97460* pNode = GetNode(pMap, &pChange->nKey);
    switch (pChange->nMode)
    {
    case 0:
        if (pNode->nValue == 0x7FFFFFFF || pNode->nValue == (int)0x80000000)
            pNode->nValue = pChange->nAmount;
        else
            pNode->nValue += pChange->nAmount;
        break;
    case 1:
        pNode->nValue = 0x7FFFFFFF;
        break;
    case 2:
        pNode->nValue = (int)0x80000000;
        break;
    }
}
