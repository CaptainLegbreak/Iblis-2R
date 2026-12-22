// 0x000000014054A6D0  pick the death mode for a unit: the default, or the alternate when its class is in the table
#include "D2Assert.h"

struct IntHashNode_14054A6D0
{
    IntHashNode_14054A6D0* pNext;           // 0x00
    int nKey;                               // 0x08
};

struct Table_140544FD0
{
    char unk0x00[0xB0];
    unsigned long long nBucketCount;        // 0xB0
    IntHashNode_14054A6D0** ppBuckets;      // 0xB8
};
Table_140544FD0* sub_0000000140544FD0();   // 0x0000000140544FD0
// iblis: differs only the hash table at 0xB0 is used here

static inline unsigned long long Hash_14054A6D0(unsigned long long nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct ClassInfo_14054A6D0
{
    char unk0x00[0x14A];
    short nClass;                           // 0x14A
};

struct Owner_14054A6D0
{
    ClassInfo_14054A6D0* pInfo;             // 0x00
};

struct Data_14054A6D0
{
    char unk0x00[0x18];
    Owner_14054A6D0* pOwner;                // 0x18
};

struct Unit_14054A6D0
{
    char unk0x00[0x0C];
    int nMode;                              // 0x0C
    char unk0x10[0xF0];
    Data_14054A6D0* pData;                  // 0x100
};

#define MODE(b) (!(b) ? 0x12 : 0xE)

// 0x000000014054A6D0
int sub_000000014054A6D0(Unit_14054A6D0* pUnit, int nType, int bAlternate, int nDefault)
{
    int nMode = pUnit == nullptr ? 0 : pUnit->nMode;
    if (nType == 0)
    {
        if (nMode == 0x12)
            nDefault = MODE(bAlternate);
    }
    else if (nType == 1 && nMode == 0xE)
        nDefault = MODE(bAlternate);


    D2_ASSERT(pUnit);
    Data_14054A6D0* pData = pUnit->pData;
    if (!pData)
        return nDefault;
    Owner_14054A6D0* pOwner = pData->pOwner;
    if (!pOwner)
        return nDefault;

    Table_140544FD0* pTable = sub_0000000140544FD0();
    int nKey = pOwner->pInfo->nClass;

    if (!pTable->ppBuckets)
        return nDefault;
    IntHashNode_14054A6D0** ppSlot = &pTable->ppBuckets[Hash_14054A6D0(nKey) & (pTable->nBucketCount - 1)];
    for (IntHashNode_14054A6D0* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    if (*ppSlot)
        nDefault = MODE(bAlternate);
    return nDefault;
}
