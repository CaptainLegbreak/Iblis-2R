struct D2ClientStrc;
struct D2UnitStrc;
struct D2GameStrc;
struct Game;
struct Unit;

struct D2ItemDataStrc
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
    char unk0x1C[0x54 - 0x1C];
    unsigned char nBodyLoc;                 // 0x54
    unsigned char nInvPage;                 // 0x55
};

struct D2PlayerDataStrc
{
    char unk0x00[0xF0];
    D2ClientStrc* pClient;                  // 0xF0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    int dwAnimMode;                         // 0x0C
    union
    {
        D2ItemDataStrc* pItemData;          // 0x10
        D2PlayerDataStrc* pPlayerData;
    };
    char unk0x18[0x40 - 0x18];
    void* pAnimSeq;                         // 0x40
    char unk0x48[0x58 - 0x48];
    int dwSeqMode;                          // 0x58
    char unk0x5C[0xB2 - 0x5C];
    unsigned short wSoundId;                // 0xB2
    char unk0xB4[0xB8 - 0xB4];
    D2UnitStrc* pSoundSync;                 // 0xB8
    char unk0xC0[0x124 - 0xC0];
    unsigned int dwFlags;                   // 0x124
    unsigned int dwFlagEx;                  // 0x128
    };

struct D2PathPointStrc
{
    unsigned short nX;                      // 0x00
    unsigned short nY;                      // 0x02
};

void sub_0000000140254410(Unit* p, int stat, int value, unsigned short layer);   // 0x0000000140254410
void sub_000000014035D530(D2ClientStrc* pClient, D2UnitStrc* pItem, unsigned int nOwnerId, int nStat, int nValue, unsigned short nLayer);   // 0x000000014035D530
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
void sub_0000000140288930(void* pInventory, D2UnitStrc* pItem);   // 0x0000000140288930
void sub_0000000140318EA0(D2GameStrc* pGame, D2UnitStrc* pItem, D2UnitStrc* pUnit, int nMode, int nNewMode);   // 0x0000000140318EA0
void sub_000000014031BC80(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused);   // 0x000000014031BC80
void sub_00000001402AA2B0(D2UnitStrc* unit);   // 0x00000001402AA2B0
D2PathPointStrc sub_000000014027E790(D2UnitStrc* pUnit);   // 0x000000014027E790
void sub_00000001403923A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nEvent, int nParam, int nMode, int nPage, int nBodyLoc, D2PathPointStrc tPoint);   // 0x00000001403923A0
void sub_0000000140255EB0(D2UnitStrc* u);   // 0x0000000140255EB0
void sub_0000000140318BC0(D2UnitStrc* pUnit);   // 0x0000000140318BC0

void sub_00000001403923A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nEvent, int nParam, int nMode, int nPage, int nBodyLoc, D2PathPointStrc tPoint);   // 0x00000001403923A0
void sub_0000000140255EB0(D2UnitStrc* u);   // 0x0000000140255EB0
void sub_0000000140318BC0(D2UnitStrc* pUnit);   // 0x0000000140318BC0

#include "D2Assert.h"

inline void ITEMS_SetItemFlag(D2UnitStrc* pItem, unsigned int nFlag)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        pItem->pItemData->dwItemFlags |= nFlag;
}

inline D2ClientStrc* UNITS_GetClient(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->dwUnitType == 0)
        return pUnit->pPlayerData->pClient;
    return nullptr;
}

inline void UNITS_RefreshInventory(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return;
    pUnit->dwFlagEx |= 1;
    if (pUnit->dwUnitType == 0)
        pUnit->dwFlagEx |= 2;
}

inline int ITEMS_GetBodyLocation(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4)
        return pItem->pItemData ? pItem->pItemData->nBodyLoc : 0;
    return 0;
}

inline int ITEMS_GetInvPage(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4)
        return pItem->pItemData ? pItem->pItemData->nInvPage : 0xFF;
    return 0xFF;
}

inline int UNITS_GetAnimMode(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwAnimMode : 0;
}

inline int UNITS_GetAnimOrSeqMode(D2UnitStrc* pUnit)
{
    if ((unsigned int)pUnit->dwUnitType <= 1 && pUnit->pAnimSeq)
        return pUnit->dwSeqMode;
    return pUnit->dwAnimMode;
}

inline void ITEMMODE_DetachItemAndUpdate(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
    sub_0000000140288930(sub_000000014027D6D0(pUnit), pItem);
    if (pItem)
    {
        const int nMode = UNITS_GetAnimOrSeqMode(pItem);
        if (nMode == 1)
            sub_0000000140318EA0(pGame, pItem, pUnit, nMode, nMode);
    }
}

inline void SUNIT_AttachSound(D2UnitStrc* pUnit, int nSoundId, D2UnitStrc* pSoundSync)
{
    D2_ASSERT(pUnit);
    pUnit->wSoundId = (unsigned short)nSoundId;
    pUnit->pSoundSync = pSoundSync;
    sub_00000001402AA2B0(pUnit);
    pUnit->dwFlags |= 0x400;
}

// After Iblis-Codex's ITEMMODE_BreakItem (1.14d 0x0055F850, Source/D2Game/ITEMS/ItemMode.cpp).
// 0x000000014031E090
void ITEMMODE_BreakItem(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
    ITEMS_SetItemFlag(pItem, 0x100);
    ITEMMODE_DetachItemAndUpdate(pGame, pUnit, pItem);

    D2ClientStrc* pClient = UNITS_GetClient(pUnit);
    sub_0000000140254410((Unit*)pItem, 72, 0, 0);
    if (pClient)
        sub_000000014035D530(pClient, pItem, 1, 72, 0, 0);

    sub_000000014031BC80(pGame, pUnit, 0);
    const D2PathPointStrc tPoint = sub_000000014027E790(pItem);
    sub_00000001403923A0(pGame, pUnit, pItem, 0, 0, UNITS_GetAnimMode(pItem), ITEMS_GetInvPage(pItem), ITEMS_GetBodyLocation(pItem), tPoint);
    sub_00000001402AA2B0(pUnit);
    UNITS_RefreshInventory(pUnit);
    sub_0000000140255EB0(pUnit);
    sub_0000000140318BC0(pUnit);
    SUNIT_AttachSound(pUnit, 9, pUnit);
}
