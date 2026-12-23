// A unit condition test with nine kinds (unit type, class, level filter, monster flags, item level field,
// item quality, game state, game-state callback, monster mods). D2R only.
#include <atomic>
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct RefCount_14027D6D0
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    std::atomic<long> nUses;                        // 0x08
    std::atomic<long> nWeaks;                       // 0x0C
};

__forceinline bool IncrementIfNonZero_14027D6D0(RefCount_14027D6D0* rep)
{
    long count = rep->nUses.load(std::memory_order_relaxed);
    while (count)
    {
        long previous = _InterlockedCompareExchange(reinterpret_cast<volatile long*>(&rep->nUses), count + 1, count);
        if (previous == count)
            return true;
        count = previous;
    }
    return false;
}

__forceinline void Release_14027D6D0(RefCount_14027D6D0* pRep)
{
    if (pRep->nUses.fetch_sub(1, std::memory_order_acq_rel) == 1)
    {
        pRep->Destroy();
        long nWeaks = pRep->nWeaks.fetch_sub(1, std::memory_order_acq_rel);
        if (nWeaks - 1 == 0)
            pRep->DeleteThis();
    }
}

struct D2UnitStrc;

struct State
{
    virtual void Slot0();
    virtual void Slot1();
    virtual int Get();
    virtual bool Test(D2UnitStrc* pUnit);
};

struct Pair
{
    State* ptr;
    RefCount_14027D6D0* rep;
};
extern Pair g_normal;   // 0x0000000141E15418
extern Pair g_special;   // 0x0000000141E15428

struct Hold
{
    State* ptr;
    RefCount_14027D6D0* rep;
    __forceinline Hold() {}
    __forceinline void Acquire(Pair& pair)
    {
        ptr = pair.ptr;
        rep = pair.rep;
        if (rep && !IncrementIfNonZero_14027D6D0(rep))
            ptr = nullptr;
    }
    __forceinline ~Hold()
    {
        if (rep)
            Release_14027D6D0(rep);
    }
};

struct D2MonsterDataStrc
{
    char unk0x00[0x1A];
    unsigned short wFlags;              // 0x1A
    char unk0x1C[4];
    unsigned char nMonUmod[9];          // 0x20
};

struct D2ItemDataStrc
{
    int dwQualityNo;                    // 0x00
};

struct D2UnitStrc
{
    int dwUnitType;                     // 0x000
    int dwClassId;                      // 0x004
    char unk0x008[8];
    void* pData;                        // 0x010
    char unk0x018[0x110];
    unsigned int dwFlagEx;              // 0x128
    char unk0x12C[0x91];
    unsigned char nVersion;             // 0x1BD
};

struct D2ItemsTxt
{
    char unk0x000[0x12E];
    short nField12E;                    // 0x12E
};

bool sub_0000000140300510(unsigned char nVersion, D2UnitStrc* pUnit, D2UnitStrc* pOwner);   // 0x0000000140300510
bool sub_0000000140300760(D2UnitStrc* pUnit, D2UnitStrc* pOwner, int nValue);   // 0x0000000140300760
D2ItemsTxt* sub_000000014025BCE0(unsigned char nVersion, int nItemId);   // 0x000000014025BCE0

inline D2UnitStrc* GetMonsterOrOwner(D2UnitStrc* pUnit, D2UnitStrc* pOwner)
{
    if (pUnit->dwUnitType != 3 && pUnit->dwUnitType != 4)
        return pUnit;
    return pOwner;
}

// 0x0000000140300880
bool sub_0000000140300880(unsigned char nVersion, int nType, D2UnitStrc* pUnit, D2UnitStrc* pOwner, int nValue)
// iblis: differs the one verified caller (0x1402C12C0) passes all four leading arguments as void*; the body reads the first as the data version byte, the second as the kind and the next two as units
{
    switch (nType)
    {
    case 0:
        if (!pUnit || nValue < 0 || nValue >= 6)
            return false;
        return pUnit->dwUnitType == nValue;
    case 1:
        if (!pUnit || nValue < 0)
            return false;
        return pUnit->dwClassId == nValue;
    case 2:
        return sub_0000000140300510(nVersion, pUnit, pOwner);
    case 3:
    {
        if (!pUnit)
            return false;
        pUnit = GetMonsterOrOwner(pUnit, pOwner);
        if (!pUnit || pUnit->dwUnitType != 1 || nValue < 0)
            return false;
        D2MonsterDataStrc* pMonsterData = (D2MonsterDataStrc*)pUnit->pData;
        if (!pMonsterData)
            return false;
        return (pMonsterData->wFlags & (unsigned short)nValue) != 0;
    }
    case 4:
    {
        if (!pUnit || pUnit->dwUnitType != 4 || nValue <= 0)
            return false;
        D2ItemsTxt* pItemsTxt = sub_000000014025BCE0(pUnit->nVersion, pUnit->dwClassId);
        int nField = -1;
        if (pItemsTxt)
            nField = pItemsTxt->nField12E;
        return nField == nValue;
    }
    case 5:
    {
        if (!pUnit || pUnit->dwUnitType != 4 || nValue <= 0)
            return false;
        D2ItemDataStrc* pItemData = (D2ItemDataStrc*)pUnit->pData;
        if (!pItemData)
            return nValue == 2;
        return pItemData->dwQualityNo == nValue;
    }
    case 6:
        return sub_0000000140300760(pUnit, pOwner, nValue);
    case 7:
    {
        bool bResult = false;
        if (pUnit)
        {
            Hold hold;
            if (pUnit->dwFlagEx & 0x4000000)
                hold.Acquire(g_special);
            else
                hold.Acquire(g_normal);
            if (hold.ptr)
                bResult = hold.ptr->Test(pUnit);
        }
        return bResult;
    }
    case 8:
    {
        if (!pUnit)
            return false;
        pUnit = GetMonsterOrOwner(pUnit, pOwner);
        if (!pUnit || pUnit->dwUnitType != 1 || nValue <= 0)
            return false;
        D2MonsterDataStrc* pMonsterData = (D2MonsterDataStrc*)pUnit->pData;
        if (!pMonsterData)
            return false;
        for (long long i = 0; i < 9; ++i)
        {
            if ((unsigned char)nValue && pMonsterData->nMonUmod[i] == (unsigned char)nValue)
                return true;
        }
        return false;
    }
    }
    return false;
}
