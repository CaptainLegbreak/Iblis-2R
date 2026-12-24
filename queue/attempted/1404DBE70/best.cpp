// 0x00000001404DBE70  pick the death mode for a unit: the default, or the alternate when its class is in the table
#include "D2Assert.h"

struct IntHashNode_1404DBE70
{
    IntHashNode_1404DBE70* pNext;           // 0x00
    int nKey;                               // 0x08
};

struct Table_1404D6780
{
    char unk0x00[0xB0];
    unsigned long long nBucketCount;        // 0xB0
    IntHashNode_1404DBE70** ppBuckets;      // 0xB8
};
Table_1404D6780* sub_00000001404D6780();   // 0x00000001404D6780
// iblis: differs only the hash table at 0xB0 is used here

static inline unsigned long long Hash_1404DBE70(unsigned long long nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

struct ClassInfo_1404DBE70
{
    char unk0x00[0x14A];
    short nClass;                           // 0x14A
};

struct Owner_1404DBE70
{
    ClassInfo_1404DBE70* pInfo;             // 0x00
};

struct Data_1404DBE70
{
    char unk0x00[0x18];
    Owner_1404DBE70* pOwner;                // 0x18
};

struct Unit_1404DBE70
{
    char unk0x00[0x0C];
    int nMode;                              // 0x0C
    char unk0x10[0xF0];
    Data_1404DBE70* pData;                  // 0x100
};

#define MODE(b) (!(b) ? 0x12 : 0xE)

// 0x00000001404DBE70
int sub_00000001404DBE70(Unit_1404DBE70* pUnit, int nType, int bAlternate, int nDefault)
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
    Data_1404DBE70* pData = pUnit->pData;
    if (!pData)
        return nDefault;
    Owner_1404DBE70* pOwner = pData->pOwner;
    if (!pOwner)
        return nDefault;

    Table_1404D6780* pTable = sub_00000001404D6780();
    int nKey = pOwner->pInfo->nClass;

    if (!pTable->ppBuckets)
        return nDefault;
    IntHashNode_1404DBE70** ppSlot = &pTable->ppBuckets[Hash_1404DBE70(nKey) & (pTable->nBucketCount - 1)];
    for (IntHashNode_1404DBE70* pNode = *ppSlot; pNode; pNode = *ppSlot)
    {
        if (nKey == pNode->nKey)
            break;
        ppSlot = &pNode->pNext;
    }
    if (*ppSlot)
        nDefault = MODE(bAlternate);
    return nDefault;
}
