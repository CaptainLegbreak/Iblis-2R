#include "D2Assert.h"
struct Node_140138B30
{
    Node_140138B30* pNext;                      // 0x00
    unsigned long long nKey;                    // 0x08
};

struct Set_140138B30
{
    unsigned long long nBuckets;                // 0x00
    Node_140138B30** pBuckets;                  // 0x08

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_140138B30* Find(unsigned long long nKey) const
    {
        if (!pBuckets)
            return 0;
        Node_140138B30** ppSlot = &pBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_140138B30* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
};

struct Inner_1401406C0
{
    int nValue;                                      // +0x00
};

struct Value_1401406C0
{
    char _unk0x00[0x10];
    Inner_1401406C0* pInner;                         // +0x10
};

struct Node_1401406C0
{
    Node_1401406C0* pNext;                           // +0x00
    unsigned long long nKey;                         // +0x08
    Value_1401406C0* pValue;                         // +0x10
};

struct HashMap_1401406C0
{
    unsigned long long nBuckets;                     // +0x00
    Node_1401406C0** ppBuckets;                      // +0x08
};

namespace
{
// 0x0000000140138B30
__declspec(noinline) bool sub_0000000140138B30_impl(const Set_140138B30* pSet, unsigned long long nKey)
{
    return pSet->Find(nKey) != 0;
}

// 0x00000001401406C0
__declspec(noinline) int sub_00000001401406C0_impl(HashMap_1401406C0* pMap, unsigned long long nKey)
{
    if (!pMap->ppBuckets)
        return 0;

    unsigned long long nHash = nKey;
    nHash = (nHash ^ (nHash >> 33)) * 0xFF51AFD7ED558CCDull;
    nHash = (nHash ^ (nHash >> 33)) * 0xC4CEB9FE1A85EC53ull;
    nHash ^= nHash >> 33;

    Node_1401406C0** ppLink = &pMap->ppBuckets[nHash & (pMap->nBuckets - 1)];
    for (Node_1401406C0* pNode = *ppLink; pNode; pNode = pNode->pNext)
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

inline bool sub_0000000140138B30(const Set_140138B30* pSet, unsigned long long nKey) { return sub_0000000140138B30_impl(pSet, nKey); }
inline int sub_00000001401406C0(HashMap_1401406C0* pMap, unsigned long long nKey) { return sub_00000001401406C0_impl(pMap, nKey); }


struct D2DataTablesStrc
{
    char pad000[0x298];
    int nFlagCount;                          // 0x298
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct PlayerData_14013CD40
{
    char pad000[0x1C];
    int n1C;                                // 0x1C
    char pad020[0xB08 - 0x20];
    unsigned int dwFlags;                   // 0xB08
};

struct Unit;
struct UnitView_14013CD40
{
    int nType;                              // 0x000
    char pad004[0x88 - 0x4];
    PlayerData_14013CD40* pData;            // 0x088
    char pad090[0x1BD - 0x90];
    unsigned char nVersion;                 // 0x1BD
};
struct D2UnitStrc;

Unit* sub_000000014013CE60();   // 0x000000014013CE60
// non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
__declspec(noalias) bool sub_000000014013D0D0(D2UnitStrc* pUnit);   // 0x000000014013D0D0
extern bool g_0000000141DDF000[];   // 0x0000000141DDF000
inline bool IsFeatureEnabled(int nId) { return g_0000000141DDF000[nId]; }
struct Request_14013D160
{
    int nUnitId;                            // 0x00
    bool bPending;                          // 0x04
};
bool sub_000000014013D160(unsigned char,Unit*,Request_14013D160*); // 0x000000014013D160
extern void* g_0000000141E076B0;   // 0x0000000141E076B0

// Opens the unit's panel: hands off to 0x14013D0D0 for a player-side unit whose data carries flag 0x20000 on a new
// enough data table; otherwise, when panel 0x18 is available, opens tab 4 with the remembered position if there is
// one.
// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_14013CD40(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// iblis: differs the unit argument is still in rcx from this function's own parameter
// 0x000000014013CD40
bool sub_000000014013CD40(Unit* pUnit)
{
    DroppedBuffer_14013CD40(3);
    if (!pUnit)
        return false;
    UnitView_14013CD40* pOwner = (UnitView_14013CD40*)sub_000000014013CE60();
    if (!pOwner)
        return false;
    switch (pOwner->nType)
    {
    case 0:
    case 1:
    case 3:
        if (DATATBLS_GetDataTables(pOwner->nVersion)->nFlagCount > 0xD1)
        {
            PlayerData_14013CD40* pData = pOwner->pData;
            if (pData && pData->n1C < 0 && (pData->dwFlags & 0x20000))
                return sub_000000014013D0D0((D2UnitStrc*)pUnit);
        }
        break;
    }
    if (!IsFeatureEnabled(0x18))
        return false;
    void* pTable = g_0000000141E076B0;
    const unsigned long long nKey = 0x8D4D18A675312BD4ull;
    Request_14013D160 tPosition;
    tPosition.bPending = false;
    if (sub_0000000140138B30((const Set_140138B30*)pTable, nKey))
    {
        tPosition.nUnitId = sub_00000001401406C0((HashMap_1401406C0*)pTable, nKey);
        tPosition.bPending = true;
    }
    if (!sub_000000014013D160(4, pUnit, &tPosition))
        return false;
    return true;
}
