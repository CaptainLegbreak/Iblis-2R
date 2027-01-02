// iblis: std:c++17
#include "D2Assert.h"
#include <string.h>

struct ItemPosition
{
    int nMode;                              // 0x00
    int nPage;                              // 0x04
    unsigned short nX;                      // 0x08
    unsigned short nY;                      // 0x0A
    int nBodyLoc;                           // 0x0C
};
struct D2UnitStrc;
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
// Writes the value it found back to the caller's expected one, like std::atomic's compare_exchange.
inline bool CompareExchange(long* pTarget, long& nExpected, long nDesired)
{
    const long nFound = _InterlockedCompareExchange(pTarget, nDesired, nExpected);
    if (nFound == nExpected)
        return true;
    nExpected = nFound;
    return false;
}
// The count block of a shared pointer, as at 0x140236970.
struct SharedCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void Release();
    long nStrong;                           // 0x08
    long nWeak;                             // 0x0C

    bool AddRefIfAlive()
    {
        long nCount;
        do
        {
            nCount = nStrong;
            if (nCount == 0)
                return false;
        } while (!CompareExchange(&nStrong, nCount, nCount + 1));
        return true;
    }
    void RemoveRef()
    {
        if (_InterlockedExchangeAdd(&nStrong, -1) == 1)
        {
            Destroy();
            if (_InterlockedExchangeAdd(&nWeak, -1) == 1)
                Release();
        }
    }
};
struct D2InventoryStrc;
struct SharedInventory
{
    D2InventoryStrc* pObject;               // 0x00
    SharedCount* pCount;                    // 0x08

    ~SharedInventory()
    {
        if (pCount)
            pCount->RemoveRef();
    }
};
struct WeakInventory
{
    D2InventoryStrc* pObject;               // 0x00
    SharedCount* pCount;                    // 0x08
};
struct D2ItemExtraDataStrc
{
    char unk0x00[0x10];
    D2UnitStrc* pNextItem;                  // 0x10
};
struct D2ItemDataStrc
{
    char unk0x00[0xA0];
    D2ItemExtraDataStrc tExtraData;         // 0xA0
};
struct D2CorpseStrc
{
    int nUnk0x00;                           // 0x00
    int nUnitId;                            // 0x04
    char unk0x08[0x8];
    D2CorpseStrc* pNext;                    // 0x10
};
struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
    char unk0x04[0x10 - 0x04];
    D2UnitStrc* pFirstItem;                 // 0x10
    char unk0x18[0x50 - 0x18];
    D2CorpseStrc* pFirstCorpse;             // 0x50
};
struct D2StatListStrc
{
    char unk0x000[0x1C];
    int dwFlags;                            // 0x01C
    char unk0x020[0xAF0 - 0x20];
    unsigned int aStates[16];               // 0xAF0
};
struct D2GameStrc
{
    char unk0x0000[0x2230];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};
struct D2ClientStrc
{
    char unk0x000[0x26C];
    int nUnitType;                          // 0x26C
    int nUnitId;                            // 0x270
    D2UnitStrc* pPlayer;                    // 0x278
    char unk0x280[0x2B0 - 0x280];
    D2GameStrc* pGame;                      // 0x2B0
    char unk0x2B8[0x4E0 - 0x2B8];
    unsigned int dwFlags;                   // 0x4E0
};
struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int dwAnimMode;                         // 0x00C
    union
    {
        D2ItemDataStrc* pItemData;          // 0x010
        D2PlayerDataStrc* pPlayerData;      // 0x010
    };
    char unk0x018[0x88 - 0x18];
    D2StatListStrc* stats;                  // 0x088
    D2InventoryStrc* tInventory;            // 0x090
    WeakInventory tSharedInventory;         // 0x098
    char unk0x0A8[0xD8 - 0xA8];
    D2GameStrc* pUnkD8;                     // 0x0D8
    char unk0x0E0[0x158 - 0xE0];
    D2UnitStrc* pListNext;                  // 0x158
    char unk0x160[0x1BD - 0x160];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x000[0x298];
    int nStatesTxtRecordCount;              // 0x298
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct Vitals_1402D1C20
{
    int aValues[10];                        // 0x00
};
struct Entry_1402D7610
{
    int nValue;                             // 0x00
    unsigned char nFlag;                    // 0x04
};
struct Storage
{
    D2UnitStrc* pUnit;                      // 0x0000
    D2InventoryStrc* pInventory;            // 0x0008
    D2GameStrc* pGame;                      // 0x0010
    D2UnitStrc* pLeftHandWeapon;            // 0x0018
    bool bNearBank;                         // 0x0020
    Vitals_1402D1C20 tVitals;                           // 0x0024
    int aGridSize4[6];                          // 0x004C
    int aGridSize0[6];                          // 0x0064
    int aGridSize3[6];                          // 0x007C
    unsigned char aCells0[16][16];          // 0x0094
    unsigned char aCells4[16][16];          // 0x0194
    unsigned char aCells3[16][16];          // 0x0294
    D2UnitStrc* aItems4[16][16];            // 0x0398
    D2UnitStrc* aItems0[16][16];            // 0x0B98
    D2UnitStrc* aItems3[16][16];            // 0x1398
    D2UnitStrc* aBodyLocs[10];              // 0x1B98
    D2UnitStrc* aBelt[16];                  // 0x1BE8
    D2UnitStrc* aSwapBodyLocs[2];           // 0x1C68
    D2UnitStrc* pCursor;                    // 0x1C78
    unsigned short nBoxes;                  // 0x1C80
    Entry_1402D7610 aOwnerEntries[0xD0];    // 0x1C84
    Entry_1402D7610 aEntries[0x31D];        // 0x2304
    unsigned long long nOwnerEntries;       // 0x3BF0
    unsigned long long nEntries;            // 0x3BF8
    unsigned short aIds[0x31D];             // 0x3C00
    unsigned short aOwnerIds[0x31D];        // 0x423A
    unsigned long long nOwnerIds;           // 0x4878
    unsigned long long nIds;                // 0x4880

    bool sub_00000001402D5820(const Storage* pOld, bool bSkipBox) const;   // 0x00000001402D5820
};
// A fixed array.
template <class T, unsigned long long N>
struct Array
{
    T aElements[N];

    T& operator[](unsigned long long n) { return aElements[n]; }
    T* data() { return aElements; }
};
// A value that may be missing.
template <class T>
struct Optional
{
    alignas(T) unsigned char aValue[sizeof(T)];
    bool bHasValue;

    Optional(const Optional& tOther);
    ~Optional() { }

    bool HasValue() const
    {
        return bHasValue;
    }
    T& Value()
    {
        D2_ASSERT(bHasValue);
        return *(T*)aValue;
    }
};
// Takes the item that lies at a position out of its inventory.
struct Lambda_1402D91A0
{
    Storage* pStorage;

    void operator()(const ItemPosition* pPosition) const;   // 0x00000001402D91A0
};
// Puts the item at a position into the inventory.
struct Lambda_1402D93D0
{
    Storage* pStorage;

    void operator()(const ItemPosition* pPosition) const;   // 0x00000001402D93D0
};
int sub_0000000140227A70(D2UnitStrc* pItem, D2UnitStrc* pUnit, void* pArg3, void* pArg4, void* pArg5, void* pArg6, int nArg7);   // 0x0000000140227A70
void sub_00000001402D1E60(D2UnitStrc* pUnit, Vitals_1402D1C20* pState);   // 0x00000001402D1E60
Optional<Storage> sub_00000001402D4C90(D2UnitStrc* pUnit, D2InventoryStrc* pInventory, D2GameStrc* pGame, D2UnitStrc** ppItems, unsigned long long nItems);   // 0x00000001402D4C90
D2UnitStrc* sub_00000001402D5700(Storage* pStorage, const ItemPosition* pPosition, bool bAll);   // 0x00000001402D5700
bool sub_00000001402D6490(Storage* pStorage, D2UnitStrc* pItem, ItemPosition* pPosition, bool bAll);   // 0x00000001402D6490
// iblis: differs the same place, under the name its other users give the struct
void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80
void INVENTORY_UpdateWeaponGUIDOnInsert(void* pInventory, void* pItem);   // 0x0000000140241890
void ITEMMODE_RecalcEquippedItemStates(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused);   // 0x00000001402D2280
int ITEMMODE_UpdateBookScrollSkillQuantity(unsigned char nVersion, D2UnitStrc* pUnit, D2UnitStrc* pItem, int bAddQuantity);   // 0x00000001402CF1A0
void ITEMMODE_RefreshSkillsForEquippedWeapons(D2UnitStrc* pUnit);   // 0x00000001402CFC20

// Its body stands here (non-original): the link knew that it leaves r8 and r9 alone.
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)   // 0x000000014032BC10
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_000000014032BC10(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->dwUnitId == nUnitId)
            return pUnit;
    return nullptr;
}
inline D2GameStrc* SUNIT_GetGame(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pUnkD8;
}
inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwUnitType : 6;
}
inline unsigned char UNITS_GetVersion(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->nItemsTxtVersion : 0;
}
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
__forceinline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (UNITS_GetUnitType(pUnit))
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    if (nState < 0 || nState >= DATATBLS_GetDataTables(UNITS_GetVersion(pUnit))->nStatesTxtRecordCount)
        return 0;
    D2StatListStrc* pStatList = pUnit->stats;
    if (pStatList && pStatList->dwFlags < 0)
        return (pStatList->aStates[(unsigned int)nState >> 5] & (1u << ((unsigned int)nState & 31))) != 0;
    return 0;
}
inline D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData;
}
inline D2ClientStrc* UNITS_GetClient(D2UnitStrc* pUnit)
{
    if (!pUnit || UNITS_GetUnitType(pUnit) != 0)
        return nullptr;
    return UNITS_GetPlayerData(pUnit)->pClient;
}
inline D2UnitStrc* CLIENTS_GetPlayer(D2ClientStrc* pClient)
{
    D2_ASSERT(pClient);
    if (pClient->dwFlags & 1)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pUnit = sub_000000014032BC80(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pUnit)
        pClient->pPlayer = nullptr;
    return pUnit;
}
inline D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit)
{
    D2InventoryStrc* const pInventory = (D2InventoryStrc*)sub_0000000140236970(pUnit);
    return pInventory;
}
// The body of 0x140236970, which the compiler put in place here.
inline D2InventoryStrc* UNITS_GetInventoryInline(D2UnitStrc* pUnit)
{
    SharedInventory tShared;
    tShared.pObject = nullptr;
    tShared.pCount = pUnit->tSharedInventory.pCount;
    if (tShared.pCount)
    {
        if (tShared.pCount->AddRefIfAlive())
            tShared.pObject = pUnit->tSharedInventory.pObject;
        else
            tShared.pCount = nullptr;
    }
    if (tShared.pObject)
        return tShared.pObject;
    return pUnit->tInventory;
}
inline D2CorpseStrc* INVENTORY_GetFirstCorpse(D2InventoryStrc* pInventory)
{
    if (!pInventory)
        return nullptr;
    if (pInventory->dwSignature != 0x1020304)
        return nullptr;
    return pInventory->pFirstCorpse;
}
inline D2CorpseStrc* INVENTORY_GetNextCorpse(D2CorpseStrc* pCorpse)
{
    if (!pCorpse)
        return nullptr;
    return pCorpse->pNext;
}
inline int INVENTORY_GetCorpseUnitId(D2CorpseStrc* pCorpse)
{
    if (!pCorpse)
        return -1;
    return pCorpse->nUnitId;
}
inline D2UnitStrc* INVENTORY_GetFirstItem(D2InventoryStrc* pInventory)
{
    if (!pInventory)
        return nullptr;
    if (pInventory->dwSignature != 0x1020304)
        return nullptr;
    return pInventory->pFirstItem;
}
inline D2ItemExtraDataStrc* ITEMS_GetExtraData(D2UnitStrc* pItem)
{
    if (!pItem)
        return nullptr;
    D2ItemDataStrc* pItemData = pItem->pItemData;
    if (!pItemData)
        return nullptr;
    return &pItemData->tExtraData;
}
inline D2UnitStrc* INVENTORY_GetNextItem(D2UnitStrc* pItem)
{
    if (!pItem)
        return nullptr;
    if (UNITS_GetUnitType(pItem) != 4)
        return nullptr;
    D2ItemExtraDataStrc* pExtraData = ITEMS_GetExtraData(pItem);
    if (!pExtraData)
        return nullptr;
    return pExtraData->pNextItem;
}
inline int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwUnitId;
}
inline bool IsOnGroundOrCarried(const ItemPosition& tPosition)
{
    return tPosition.nMode == 2 || (tPosition.nMode == 0 && tPosition.nPage == 0);
}
inline void UpdateQuantity(D2UnitStrc* pUnit, D2UnitStrc* pItem, int bAdd)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pItem);
    if (UNITS_GetUnitType(pUnit) != 0)
        return;
    ITEMMODE_UpdateBookScrollSkillQuantity(UNITS_GetVersion(pUnit), pUnit, pItem, bAdd);
}
template <class Iter, class Func> inline void ForEach(Iter pFirst, Iter pLast, Func tFunc)
{
    for (Iter p = pFirst; p != pLast; ++p)
        tFunc(p);
}
inline void TakeItems(Storage* pStorage, const ItemPosition* pPositions, unsigned long long nPositions)
{
    ForEach(pPositions, pPositions + nPositions, Lambda_1402D91A0{ pStorage });
}
inline D2UnitStrc* RemoveItem(Storage* pStorage, const ItemPosition& tPosition, bool bAll)
{
    return sub_00000001402D5700(pStorage, &tPosition, bAll);
}
inline bool PlaceItem(Storage* pStorage, D2UnitStrc* pItem, const ItemPosition& tPosition, bool bAll)
{
    return sub_00000001402D6490(pStorage, pItem, const_cast<ItemPosition*>(&tPosition), bAll);
}
inline void PutItems(Storage* pStorage, const ItemPosition* pPositions, unsigned long long nPositions)
{
    ForEach(pPositions, pPositions + nPositions, Lambda_1402D93D0{ pStorage });
}
// Says whether the unit meets what every item that was put on asks for; the other weapon set doesn't count.
inline bool CanWearNewItems(const Storage* pNew, const Storage* pOld)
{
    for (unsigned int nBodyLoc = 1; nBodyLoc < 11; ++nBodyLoc)
    {
        D2UnitStrc* pItem = pNew->aBodyLocs[nBodyLoc - 1];
        if (!pItem)
            continue;
        if (pItem == pOld->aBodyLocs[nBodyLoc - 1])
            continue;
        if (nBodyLoc == 5 && pNew->aBodyLocs[nBodyLoc - 1] == pOld->aSwapBodyLocs[1])
            continue;
        if (nBodyLoc == 4 && pNew->aBodyLocs[nBodyLoc - 1] == pOld->aSwapBodyLocs[0])
            continue;
        if (!sub_0000000140227A70(pItem, pNew->pUnit, nullptr, nullptr, nullptr, nullptr, 0))
            return false;
    }
    return true;
}
inline void UpdateWeapons(Storage* pNew, const Storage* pOld)
{
    D2UnitStrc* pLeft = pNew->aBodyLocs[4];
    D2UnitStrc* pRight = pNew->aBodyLocs[3];
    const bool bLeftChanged = pLeft != pOld->aBodyLocs[4];
    const bool bRightChanged = pRight != pOld->aBodyLocs[3];
    if (pRight && bRightChanged)
        INVENTORY_UpdateWeaponGUIDOnInsert(pNew->pInventory, pRight);
    if (pLeft && bLeftChanged)
        INVENTORY_UpdateWeaponGUIDOnInsert(pNew->pInventory, pLeft);
}

inline D2UnitStrc* FindItem(D2UnitStrc* pUnit, int nItemId)
{
    return SUNIT_GetServerUnit(SUNIT_GetGame(pUnit), 4, nItemId);
}
inline void UpdateBooks(D2UnitStrc* pUnit, const ItemPosition& tFrom, const ItemPosition& tTo, const int& nId)
{
    if (IsOnGroundOrCarried(tFrom) && !IsOnGroundOrCarried(tTo))
        UpdateQuantity(pUnit, FindItem(pUnit, nId), 0);
    if (!IsOnGroundOrCarried(tFrom) && IsOnGroundOrCarried(tTo))
        UpdateQuantity(pUnit, FindItem(pUnit, nId), 1);
}

// Moves items of a unit from their places to new ones when all of them are where the caller says and everything fits
// afterwards, and brings a player's weapons and skills up to date. Puts everything back when the unit can't wear
// what it got.
// 0x00000001402D7E10
bool sub_00000001402D7E10(D2UnitStrc* pUnit, const ItemPosition* pFrom, const ItemPosition* pTo, const int* pIds,
                          unsigned long long nItems)
{
    Array<D2UnitStrc*, 0xD0> aCorpseItems;
    unsigned long long nCorpseItems = 0;
    D2UnitStrc* pOwner = STATES_CheckState(pUnit, 7) ? CLIENTS_GetPlayer(UNITS_GetClient(pUnit)) : pUnit;
    for (D2CorpseStrc* pCorpse = INVENTORY_GetFirstCorpse(UNITS_GetInventory(pOwner)); pCorpse; pCorpse = INVENTORY_GetNextCorpse(pCorpse))
    {
        const int nCorpseId = INVENTORY_GetCorpseUnitId(pCorpse);
        D2UnitStrc* pCorpseUnit = SUNIT_GetServerUnit(SUNIT_GetGame(pUnit), 0, nCorpseId);
        if (pCorpseUnit && UNITS_GetInventory(pCorpseUnit))
        {
            for (D2UnitStrc* pItem = INVENTORY_GetFirstItem(UNITS_GetInventory(pCorpseUnit)); pItem; pItem = INVENTORY_GetNextItem(pItem))
                aCorpseItems[nCorpseItems++] = pItem;
        }
    }

    Optional<Storage> tResult = sub_00000001402D4C90(pUnit, UNITS_GetInventoryInline(pUnit), SUNIT_GetGame(pUnit), aCorpseItems.data(), nCorpseItems);
    if (!tResult.HasValue())
        return false;

    Storage& tOld = tResult.Value();
    Storage* const pOld = &tOld;
    Storage tNew = *pOld;
    
    Array<D2UnitStrc*, 0x31D> aItems;
    for (unsigned long long i = 0; i < nItems; ++i)
    {
        D2UnitStrc* pItem = sub_00000001402D5700(&tNew, &pFrom[i], false);
        aItems[i] = pItem;
        if (!pItem || UNITS_GetUnitId(aItems[i]) != pIds[i])
            return false;
    }
    for (unsigned long long i = 0; i < nItems; ++i)
        if (!sub_00000001402D6490(&tNew, aItems[i], const_cast<ItemPosition*>(&pTo[i]), false))
            return false;
    if (!tNew.sub_00000001402D5820(pOld, false))
        return false;

    TakeItems(pOld, pFrom, nItems);
    PutItems(&tNew, pTo, nItems);
    if (STATES_CheckState(pUnit, 0xBA) || STATES_CheckState(pUnit, 7))
        return true;

    UpdateWeapons(&tNew, pOld);
    ITEMMODE_RecalcEquippedItemStates(tNew.pGame, tNew.pUnit, 0);
    if (!CanWearNewItems(&tNew, pOld))
    {
        TakeItems(&tNew, pTo, nItems);
        PutItems(pOld, pFrom, nItems);
        UpdateWeapons(pOld, pOld);
        ITEMMODE_RecalcEquippedItemStates(pOld->pGame, pOld->pUnit, 0);
        sub_00000001402D1E60(pOld->pUnit, &pOld->tVitals);
        return false;
    }
    for (unsigned long long i = 0; i < nItems; ++i)
    {
        if (IsOnGroundOrCarried(pFrom[i]) && !IsOnGroundOrCarried(pTo[i]))
            UpdateQuantity(pUnit, FindItem(pUnit, pIds[i]), 0);
        if (!IsOnGroundOrCarried(pFrom[i]) && IsOnGroundOrCarried(pTo[i]))
            UpdateQuantity(pUnit, FindItem(pUnit, pIds[i]), 1);
    }
    ITEMMODE_RefreshSkillsForEquippedWeapons(pUnit);
    return true;
}
