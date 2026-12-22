#include "D2Assert.h"
struct Node_140167010
{
    Node_140167010* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
};

struct Set_140167010
{
    unsigned long long nBuckets;                // 0x00
    Node_140167010** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_140167010* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_140167010** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_140167010* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

struct Inner_14016E920
{
    int nValue;                                      // +0x00
};

struct Value_14016E920
{
    char _unk0x00[0x10];
    Inner_14016E920* pInner;                         // +0x10
};

struct Node_14016E920
{
    Node_14016E920* pNext;                           // +0x00
    unsigned long long nKey;                         // +0x08
    Value_14016E920* pValue;                         // +0x10
};

struct HashMap_14016E920
{
    unsigned long long nBuckets;                     // +0x00
    Node_14016E920** ppBuckets;                      // +0x08
};

namespace
{
// 0x0000000140167010
__declspec(noinline) bool sub_0000000140167010_impl(const Set_140167010* pSet, unsigned long long nKey)
{
    return pSet->Find(nKey) != 0;
}

// 0x000000014016E920
__declspec(noinline) int sub_000000014016E920_impl(HashMap_14016E920* pMap, unsigned long long nKey)
{
    if (!pMap->ppBuckets)
        return 0;

    unsigned long long nHash = nKey;
    nHash = (nHash ^ (nHash >> 33)) * 0xFF51AFD7ED558CCDull;
    nHash = (nHash ^ (nHash >> 33)) * 0xC4CEB9FE1A85EC53ull;
    nHash ^= nHash >> 33;

    Node_14016E920** ppLink = &pMap->ppBuckets[nHash & (pMap->nBuckets - 1)];
    for (Node_14016E920* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
    }

    if (!*ppLink)
        return 0;
    return (*ppLink)->pValue->pInner->nValue;
}
}

inline bool sub_0000000140167010(const Set_140167010* pSet, unsigned long long nKey) { return sub_0000000140167010_impl(pSet, nKey); }
inline int sub_000000014016E920(HashMap_14016E920* pMap, unsigned long long nKey) { return sub_000000014016E920_impl(pMap, nKey); }


struct D2DataTablesStrc
{
    char pad000[0x2D0];
    int nFlagCount;                          // 0x2D0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct PlayerData_14016B140
{
    char pad000[0x1C];
    int n1C;                                // 0x1C
    char pad020[0xB48 - 0x20];
    unsigned int dwFlags;                   // 0xB48
};

struct Unit;
struct UnitView_14016B140
{
    int nType;                              // 0x000
    char pad004[0x88 - 0x04];
    PlayerData_14016B140* pData;            // 0x088
    char pad090[0x1BD - 0x90];
    unsigned char nVersion;                 // 0x1BD
};
struct D2UnitStrc;

Unit* sub_000000014016B260();   // 0x000000014016B260
// non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
__declspec(noalias) bool sub_000000014016B4D0(D2UnitStrc* pUnit);   // 0x000000014016B4D0
bool sub_00000001400A03E0(int nId);   // 0x00000001400A03E0
struct Request_14016B530
{
    int nUnitId;                            // 0x00
    bool bPending;                          // 0x04
};
bool sub_000000014016B530(unsigned char,Unit*,Request_14016B530*); // 0x000000014016B530
extern void* g_0000000141EF6918;   // 0x0000000141EF6918

// Opens the unit's panel: hands off to 0x14016B4D0 for a player-side unit whose data carries flag 0x20000 on a new
// enough data table; otherwise, when panel 0x18 is available, opens tab 4 with the remembered position if there is
// one.
// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_14016B140(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// iblis: differs the unit argument is still in rcx from this function's own parameter
// 0x000000014016B140
bool sub_000000014016B140(Unit* pUnit)
{
    DroppedBuffer_14016B140(3);
    if (!pUnit)
        return false;
    UnitView_14016B140* pOwner = (UnitView_14016B140*)sub_000000014016B260();
    if (!pOwner)
        return false;
    switch (pOwner->nType)
    {
    case 0:
    case 1:
    case 3:
        if (DATATBLS_GetDataTables(pOwner->nVersion)->nFlagCount > 0xD1)
        {
            PlayerData_14016B140* pData = pOwner->pData;
            if (pData && pData->n1C < 0 && (pData->dwFlags & 0x20000))
                return sub_000000014016B4D0((D2UnitStrc*)pUnit);
        }
        break;
    }
    if (!sub_00000001400A03E0(0x18))
        return false;
    void* pTable = g_0000000141EF6918;
    const unsigned long long nKey = 0x8D4D18A675312BD4ull;
    Request_14016B530 tPosition;
    tPosition.bPending = false;
    if (sub_0000000140167010((const Set_140167010*)pTable, nKey))
    {
        tPosition.nUnitId = sub_000000014016E920((HashMap_14016E920*)pTable, nKey);
        tPosition.bPending = true;
    }
    if (!sub_000000014016B530(4, pUnit, &tPosition))
        return false;
    return true;
}
