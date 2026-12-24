#include "D2Assert.h"
#include <cstring>

struct D2UnitStrc;
struct ItemData_1402FFB40
{
    char unk0x00[0x18];
    unsigned int flags;                     // 0x18
    char unk0x1C[0x3C];
    int n58;                                // 0x58
};
struct D2UnitStrc
{
    int type;                               // 0x00
    unsigned int classId;                   // 0x04
    int nId;                                // 0x08
    int mode;                               // 0x0C
    ItemData_1402FFB40* data;               // 0x10
    char unk0x18[0x10C];
    unsigned int dwFlags;                   // 0x124
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x2C];
    D2UnitStrc* pListNext;                  // 0x158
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

// A packet that names up to three items with the place each is in and the place it goes to.
#pragma pack(push, 1)
struct ItemPlaces_1402FFB40
{
    int nItemId;                            // 0x00
    unsigned char nFrom;                    // 0x04
    unsigned char nTo;                      // 0x05
};
struct ItemsPacket_1402FFB40
{
    unsigned char nPacketId;                // 0x00
    int nItemId;                            // 0x01
    unsigned char nPlace;                   // 0x05
    ItemPlaces_1402FFB40 aItems[3];         // 0x06
};
#pragma pack(pop)

struct D2Object140243430Strc;
D2Object140243430Strc* sub_0000000140243430(D2Object140243430Strc* pObject);   // 0x0000000140243430
struct D2Object140243430Strc
{
    int nType;                              // 0x00
    int nValue;                             // 0x04
    int n8;                                 // 0x08
    int nC;                                 // 0x0C

    D2Object140243430Strc() { sub_0000000140243430(this); }
};

bool sub_000000014030CFC0(D2UnitStrc* pPlayer, const ItemsPacket_1402FFB40* pPacket, unsigned long long* pCount, int* pItemIds,
                          D2Object140243430Strc* pFrom, D2Object140243430Strc* pTo);   // 0x000000014030CFC0
struct Unit357E70;
bool sub_00000001402D7E10(Unit357E70* pUnit, void* pContext, Unit357E70* pOther, void* pData, unsigned long long nCount);   // 0x00000001402D7E10
void sub_0000000140347120(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int bMore, int nEvent, int nType, int nIndex,
                          int nAction, int nTarget);   // 0x0000000140347120
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540

// Its body in view (non-original): the link knew that it leaves r8 and r9 alone.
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
inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitGUID)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppBucket = sub_000000014032BC10(nUnitType, pGame, nUnitGUID);
    if (ppBucket)
    {
        for (D2UnitStrc* pUnit = *ppBucket; pUnit; pUnit = pUnit->pListNext)
        {
            if (pUnit->nId == nUnitGUID)
                return pUnit;
        }
    }
    return nullptr;
}
inline bool SUNIT_FindItem(D2GameStrc* pGame, int nItemId, D2UnitStrc** ppItem)
{
    *ppItem = SUNIT_GetServerUnit(pGame, 4, nItemId);
    return *ppItem != nullptr;
}
inline ItemData_1402FFB40* ITEMS_GetItemData(D2UnitStrc* pItem)
{
    return pItem && pItem->type == 4 ? pItem->data : nullptr;
}
inline void ITEMS_SetValue58(D2UnitStrc* pItem, int nValue)
{
    ItemData_1402FFB40* pItemData = ITEMS_GetItemData(pItem);
    if (pItemData)
        pItemData->n58 = nValue;
}
inline void ITEMS_SetItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int bSet)
{
    if (pItem->type != 4)
        return;
    ItemData_1402FFB40* pItemData = pItem->data;
    if (!pItemData)
        return;
    if (bSet)
        pItemData->flags |= dwFlag;
    else
        pItemData->flags &= ~dwFlag;
}
inline void SetSecondaryFlag(D2UnitStrc* pUnit, unsigned int dwFlag)
{
    if (pUnit)
        pUnit->secondaryFlags |= dwFlag;
}
inline void MarkForUpdate(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return;
    SetSecondaryFlag(pUnit, 1);
    if (pUnit->type == 0)
        SetSecondaryFlag(pUnit, 2);
}

// Handles the packet with which a player moves one item, and up to three more it lands on.
// 0x00000001402FFB40
int sub_00000001402FFB40(D2GameStrc* pGame, D2UnitStrc* pPlayer, const ItemsPacket_1402FFB40* pPacket, int nSize)
{
    D2_ASSERT(nSize == sizeof(ItemsPacket_1402FFB40));
    ItemsPacket_1402FFB40 tPacket;
    memcpy(&tPacket, pPacket, nSize);
    unsigned long long nCount = 0;
    struct { int a[4]; } tItemIds;
    D2Object140243430Strc aFrom[4];
    D2Object140243430Strc aTo[4];
    if (!sub_000000014030CFC0(pPlayer, &tPacket, &nCount, tItemIds.a, aFrom, aTo))
        return 1;
    const unsigned long long nItems = nCount;
    if (!sub_00000001402D7E10(reinterpret_cast<Unit357E70*>(pPlayer), aFrom, reinterpret_cast<Unit357E70*>(aTo), tItemIds.a, nItems))
        return 1;
    D2UnitStrc* pItem = nullptr;
    SUNIT_FindItem(pGame, tItemIds.a[0], &pItem);
    ITEMS_SetValue58(pItem, static_cast<unsigned short>(aFrom[0].n8));
    sub_0000000140347120(pGame, pPlayer, pItem, 0, 0x800, aTo[0].nType, aTo[0].nValue, aTo[0].nC, aFrom[0].n8);
    ITEMS_SetValue58(pItem, 0);
    for (unsigned long long i = 1; i < nItems; ++i)
    {
        D2UnitStrc* pOther = SUNIT_GetServerUnit(pGame, 4, tItemIds.a[i]);
        if (pOther)
        {
            ITEMS_SetItemFlag(pOther, 0x400, 1);
            ITEMS_SetItemFlag(pOther, 0x4000, 0);
        }
        sub_0000000140347120(pGame, pPlayer, pOther, 1, 0, aTo[i].nType, aTo[i].nValue, aTo[i].nC, aTo[i].n8);
    }
    sub_0000000140262540(pPlayer);
    MarkForUpdate(pPlayer);
    return 0;
}
