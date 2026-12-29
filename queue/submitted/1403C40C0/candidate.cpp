#include "D2Assert.h"

struct D2GameStrc;
#define BDONE const bool bDone =
struct D2ClientStrc;
struct StatList;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char p00C[0x7C];
    StatList* stats;                        // 0x088
    char p090[0x12D];
    unsigned char tableIndex;               // 0x1BD
};

struct Allocator_140B3AC60
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* p);
};
Allocator_140B3AC60* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs called with this source file's own structures

struct ItemPosition
{
    int nMode;                              // 0x00
    int nPage;                              // 0x04
    unsigned short nX;                      // 0x08
    unsigned short nY;                      // 0x0A
    int nBodyLoc;                           // 0x0C
};

template<class T>
struct BlzArray
{
    T* pData;                               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    ~BlzArray()
    {
        if (!bNotOwned)
        {
            T* p = pData;
            sub_0000000140B3AC60()->Free(p);
            pData = nullptr;
        }
    }
    T* data() { return pData; }
    unsigned long long size() const { return nCount; }
};

template<class T, unsigned long long N>
struct BlzFixedArray : BlzArray<T>
{
    char aBuffer[N * sizeof(T)];            // 0x18

    BlzFixedArray()
    {
        this->pData = reinterpret_cast<T*>(aBuffer);
        this->nCount = 0;
        this->nCapacity = N;
        this->bNotOwned = 1;
    }
};

typedef BlzFixedArray<ItemPosition, 0x11D> PositionArray;
typedef BlzFixedArray<int, 0x11D> ItemIdArray;

template<class F>
struct BlzScopeGuard
{
    F fn;
    bool bActive;

    BlzScopeGuard(F&& f) : fn(f), bActive(true) {}
    ~BlzScopeGuard()
    {
        if (bActive)
        {
            fn();
            bActive = false;
        }
    } 
    void Dismiss() { bActive = false; }
};
template<class F> inline BlzScopeGuard<F> MakeGuard(F&& f) { return BlzScopeGuard<F>(static_cast<F&&>(f)); }

struct Array_1401254E0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10
};

struct D2TradeStrc
{
    int nTradeId;                           // 0x00
    int nPlayerTradeId;                     // 0x04
    int nUnitGUID;                          // 0x08
    unsigned int nGold;                     // 0x0C
    int nAccepted;                          // 0x10
    int nUnk14;                             // 0x14
    Array_1401254E0 aItems[4];              // 0x18
};

struct Record_1400DD5D0;
struct StatRecord;
struct Unit;
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char nVersion, int nStat);   // 0x00000001400DD5D0
int GetTotal(StatList* pStats, int nLayerStat, StatRecord* pRecord);   // 0x000000014020BB70
int sub_000000014020E750(Unit* unit, int stat, unsigned short layer);   // 0x000000014020E750
int sub_000000014023CC10(Unit* unit);   // 0x000000014023CC10
void sub_000000014020E6B0(D2UnitStrc* pUnit, int nStat, int nValue);   // 0x000000014020E6B0
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E5D0
bool sub_00000001403C34B0(D2GameStrc* pGame, D2TradeStrc* pTrade, PositionArray* pFrom, ItemIdArray* pFromIds, PositionArray* pTo, ItemIdArray* pToIds);   // 0x00000001403C34B0
void sub_00000001403C3D00(D2UnitStrc* pPlayer, int* pItemIds);   // 0x00000001403C3D00
bool sub_00000001403C3E30(D2UnitStrc* pPlayer, const int* pItemIds);   // 0x00000001403C3E30
bool sub_00000001402D8700(D2UnitStrc* pUnit, ItemPosition* pArg2, ItemPosition* pPosition, int* pArg4, int* pItemIds, unsigned long long nArg6, unsigned long long nItems, bool bArg8);   // 0x00000001402D8700
// iblis: differs called with this source file's own structures
bool sub_00000001402D13C0(D2UnitStrc* pUnit, ItemPosition* pPosition, int* pItemIds, unsigned long long nItems, bool bArg5);   // 0x00000001402D13C0
// iblis: differs called with this source file's own structures

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline int STATLIST_GetUnitStat(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    Record_1400DD5D0* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(pStats, (nStat << 16) + nLayer, reinterpret_cast<StatRecord*>(pRecord));
}

int UNITS_GetBankGoldLimit(D2UnitStrc* pUnit);

__forceinline void STATLIST_AddGold(D2UnitStrc* pUnit, int nStat, int nValue)
{
    if (!pUnit)
        return;
    const int nTotal = sub_000000014020E750((Unit*)pUnit, nStat, 0) + nValue;
    if (nTotal < 0)
    {
        STATLIST_SetUnitStat(pUnit, nStat, 0, 0);
        return;
    }
    if (UNITS_GetUnitType(pUnit) == 0)
    {
        switch (nStat)
        {
        case 14:
            if (nTotal > sub_000000014023CC10((Unit*)pUnit))
            {
                STATLIST_SetUnitStat(pUnit, nStat, 0, 0);
                return;
            }
            break;
        case 15:
            if (nTotal > UNITS_GetBankGoldLimit(pUnit))
            {
                STATLIST_SetUnitStat(pUnit, nStat, 0, 0);
                return;
            }
            break;
        }
    }
    sub_000000014020E6B0(pUnit, nStat, nValue);
}

// Carries out a trade between two players: checks the gold of both, takes the items out of both inventories, puts them
// where the other wants them, and moves the gold. Every step that worked is taken back when a later one fails.
// 0x00000001403C40C0
bool sub_00000001403C40C0(D2GameStrc* pGame, D2ClientStrc* pClient, D2UnitStrc* pPlayer, D2TradeStrc* pTrade, D2ClientStrc* pOtherClient, D2UnitStrc* pOther, D2TradeStrc* pOtherTrade)
{
    PositionArray tFrom;
    PositionArray tOtherFrom;
    PositionArray tTo;
    PositionArray tOtherTo;
    ItemIdArray tFromIds;
    ItemIdArray tOtherFromIds;
    ItemIdArray tToIds;
    ItemIdArray tOtherToIds;
    if (!sub_00000001403C34B0(pGame, pTrade, &tFrom, &tFromIds, &tTo, &tToIds))
        return false;
    if (!sub_00000001403C34B0(pGame, pOtherTrade, &tOtherFrom, &tOtherFromIds, &tOtherTo, &tOtherToIds))
        return false;
    const int nGold = pTrade->nGold;
    const int nOtherGold = pOtherTrade->nGold;
    const int nCarried = STATLIST_GetUnitStat(pPlayer, 14, 0);
    const int nOtherCarried = STATLIST_GetUnitStat(pOther, 14, 0);
    const int nLimit = sub_000000014023CC10((Unit*)pPlayer);
    const int nOtherLimit = sub_000000014023CC10((Unit*)pOther);
    int aBefore[12];
    sub_00000001403C3D00(pPlayer, aBefore);
    int aOtherBefore[12];
    sub_00000001403C3D00(pOther, aOtherBefore);
    if ((unsigned int)nGold > 0x7FFFFFFF || (unsigned int)nOtherGold > 0x7FFFFFFF || nCarried < 0 || nOtherCarried < 0 || nLimit < 0 || nOtherLimit < 0)
        return false;
    if (nCarried > nLimit || nOtherCarried > nOtherLimit)
        return false;
    if (nGold > nCarried || nLimit - (nCarried - nGold) < nOtherGold)
        return false;
    if (nOtherGold > nOtherCarried || nOtherLimit - (nOtherCarried - nOtherGold) < nGold)
        return false;
    if (!sub_00000001402D8700(pPlayer, tFrom.data(), nullptr, tFromIds.data(), nullptr, tFrom.size(), 0, false))
        return false;
    if (!sub_00000001402D8700(pOther, tOtherFrom.data(), nullptr, tOtherFromIds.data(), nullptr, tOtherFrom.size(), 0, false))
        return false;
    if (!sub_00000001402D8700(pPlayer, nullptr, tFrom.data(), nullptr, tFromIds.data(), 0, tFrom.size(), false))
        return false;
    auto tGuard1 = MakeGuard([&pPlayer, &tFrom, &tFromIds]() { BDONE sub_00000001402D13C0(pPlayer, tFrom.data(), tFromIds.data(), tFrom.size(), false); D2_ASSERT(bDone); });
    if (!sub_00000001402D8700(pOther, nullptr, tOtherFrom.data(), nullptr, tOtherFromIds.data(), 0, tOtherFrom.size(), false))
        return false;
    auto tGuard2 = MakeGuard([&pOther, &tOtherFrom, &tOtherFromIds]() { BDONE sub_00000001402D13C0(pOther, tOtherFrom.data(), tOtherFromIds.data(), tOtherFrom.size(), false); D2_ASSERT(bDone); });
    if (!sub_00000001402D13C0(pPlayer, tTo.data(), tToIds.data(), tTo.size(), false))
        return false;
    auto tGuard3 = MakeGuard([&pPlayer, &tTo, &tToIds]() { BDONE sub_00000001402D8700(pPlayer, nullptr, tTo.data(), nullptr, tToIds.data(), 0, tTo.size(), true); D2_ASSERT(bDone); });
    if (!sub_00000001402D13C0(pOther, tOtherTo.data(), tOtherToIds.data(), tOtherTo.size(), false))
        return false;
    auto tGuard4 = MakeGuard([&pOther, &tOtherTo, &tOtherToIds]() { BDONE sub_00000001402D8700(pOther, nullptr, tOtherTo.data(), nullptr, tOtherToIds.data(), 0, tOtherTo.size(), true); D2_ASSERT(bDone); });
    if (!sub_00000001403C3E30(pPlayer, aBefore) || !sub_00000001403C3E30(pOther, aOtherBefore))
        return false;
    tGuard4.Dismiss();
    tGuard3.Dismiss();
    tGuard2.Dismiss();
    tGuard1.Dismiss();
    STATLIST_AddGold(pPlayer, 14, nOtherGold - nGold);
    STATLIST_AddGold(pOther, 14, nGold - nOtherGold);
    return true;
}
