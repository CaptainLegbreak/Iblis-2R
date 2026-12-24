#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char p00[0x2230];
    D2UnitStrc* pPlayerList[128];          // 0x2230
    D2UnitStrc* pMonsterList[128];         // 0x2630
    D2UnitStrc* pObjectList[128];          // 0x2A30
    D2UnitStrc* pItemList[128];            // 0x2E30
    D2UnitStrc* pMissileList[128];         // 0x3230
};
struct Point16
{
    unsigned short nX;
    unsigned short nY;
};
struct Holder
{
    D2UnitStrc** ppUnit;                    // 0x00
    bool bChanged;                          // 0x08
};
#pragma pack(push, 1)
struct Request
{
    unsigned int nUnitId;                   // 0x0000
    char p04[4];
    D2GameStrc* pGame;                      // 0x0008
    unsigned char n10;                      // 0x0010
    char p11[7];
    unsigned long long nCount;              // 0x0018
    char a20[0x2000];                       // 0x0020
    char a2020[0x801];                      // 0x2020
    int nNpcGUID;                           // 0x2821
    int n2825;                              // 0x2825
};
#pragma pack(pop)
struct D2ItemDataStrc;
struct D2ItemExtraStrc
{
    char p00[0x10];
    D2UnitStrc* pNextItem;                  // 0x10
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int id;                        // 0x008
    int dwAnimMode;                         // 0x00C
    D2ItemDataStrc* pItemData;              // 0x010
    char p18[0x140];
    D2UnitStrc* pListNext;                  // 0x158
};
struct D2ItemDataStrc
{
    char p00[0x18];
    unsigned int dwFlags;                   // 0x18
    char p1C[0x39];
    unsigned char n55;                      // 0x55
    char p56[0x4A];
    D2ItemExtraStrc tExtra;                 // 0xA0
};
struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
    char p04[0xC];
    D2UnitStrc* pFirstItem;                 // 0x10
};
void sub_0000000140357DC0(Holder* pHolder);   // 0x0000000140357DC0
// iblis: differs the definition names only the unit it reads through the holder
D2UnitStrc* sub_00000001403C3C30(D2UnitStrc* pUnit, int nUnitId);   // 0x00000001403C3C30
D2UnitStrc* sub_000000014028A2A0(D2UnitStrc* pPlayer);   // 0x000000014028A2A0
D2InventoryStrc* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
int sub_000000014028A330(D2UnitStrc* pPlayer, unsigned char nPage, int nArg3, int nArg4, int nArg5);   // 0x000000014028A330
bool sub_0000000140321BF0(D2UnitStrc* pUnit, void* pArg2, void* pArg3, void* pArg4, void* pArg5, unsigned long long nArg6, unsigned long long nArg7, bool bArg8);   // 0x0000000140321BF0
void sub_00000001403C1FE0(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pNpc, int nArg4, bool bArg5, bool bArg6);   // 0x00000001403C1FE0
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);

// The verified bucket lookup, kept here so the compiler sees which registers it leaves alone, as the original's
// whole-program build did.
// 0x0000000140377260
static D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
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

inline D2UnitStrc* FindUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->id == nUnitId)
            return pUnit;
    return nullptr;
}

inline int CountCubeItems(D2UnitStrc* pPlayer)
{
    const int nCount = sub_000000014028A330(pPlayer, 0, 0, 0, 0);
    return sub_000000014028A330(pPlayer, 3, 0, 0, nCount);
}

struct GoldGuard
{
    Holder t;
    GoldGuard(D2UnitStrc*& pUnit) { t.ppUnit = &pUnit; t.bChanged = true; }
    ~GoldGuard() { sub_0000000140357DC0(&t); }
};


// Runs a player's cube transmute request: checks the item count the client saw against the server's, has the
// transmute done, and resends the player's gold if it was left unchanged.
// 0x000000014034F7F0
void sub_000000014034F7F0(Request* pRequest, bool bValid)
{
    Request* const& rRequest = pRequest;
    D2UnitStrc* pUnit = FindUnit(rRequest->pGame, 0, rRequest->nUnitId);
    if (!pUnit)
        return;
    GoldGuard tGuard(pUnit);
    if (!bValid)
        return;

    D2UnitStrc* pBox = sub_000000014028A2A0(pUnit);
    int nCount;
    if (!pBox)
    {
        if (pRequest->n10)
            return;
        nCount = 0;
        D2InventoryStrc* pInventory = sub_000000014027D6D0(pUnit);
        if (pInventory && pInventory->dwSignature == 0x01020304)
        {
            D2UnitStrc* pItem = pInventory->pFirstItem;
            while (pItem)
            {
                if (pItem->dwAnimMode == 0)
                {
                    if (pItem->dwUnitType != 4)
                        break;
                    if (pItem->pItemData && !pItem->pItemData->n55 && !(pItem->pItemData->dwFlags & 0x10))
                        ++nCount;
                }
                if (pItem->dwUnitType != 4 || !pItem->pItemData)
                    break;
                D2ItemExtraStrc* pExtra = &pItem->pItemData->tExtra;
                if (!pExtra)
                    break;
                pItem = pExtra->pNextItem;
            }
        }
    }

    else
    {
        nCount = CountCubeItems(pUnit);
    }

    if (pRequest->nCount != nCount)
        return;
    if (!sub_0000000140321BF0(pUnit, pRequest->a20, nullptr, pRequest->a2020, nullptr, pRequest->nCount, 0, false))
        return;
    const int nNpcGUID = pRequest->nNpcGUID;
    const int n2825 = pRequest->n2825;
    tGuard.t.bChanged = false;
    D2UnitStrc* pNpc = sub_00000001403C3C30(pUnit, nNpcGUID);
    sub_00000001403C1FE0(pRequest->pGame, pUnit, pNpc, n2825, true, pBox != nullptr);
}
