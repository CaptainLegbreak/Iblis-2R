#include "D2Assert.h"

struct D2ClientStrc;
struct D2UnitDataStrc_1402D2C70
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18, an item's
    char unk0x1C[0x38];
    unsigned char nBodyLoc;                 // 0x54, an item's
    unsigned char nInvPage;                 // 0x55, an item's
    char unk0x56[0x9A];
    D2ClientStrc* pClient;                  // 0xF0, a player's
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int nUnitId;                            // 0x008
    int mode;                               // 0x00C
    D2UnitDataStrc_1402D2C70* pUnitData;    // 0x010
    char unk0x018[0x9A];
    unsigned short wUpdateMode;             // 0x0B2
    char unk0x0B4[4];
    D2UnitStrc* pUpdateTarget;              // 0x0B8
    char unk0x0C0[0x64];
    unsigned int dwFlags;                   // 0x124
    unsigned int secondaryFlags;            // 0x128
};
struct D2GameStrc;
struct D2PathPointStrc
{
    unsigned short X;
    unsigned short Y;
};
typedef void (*PLAYERCALLBACK)(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);

void sub_00000001402D4970(D2GameStrc* pGame, D2UnitStrc* pItem, D2UnitStrc* pUnit);   // 0x00000001402D4970
D2PathPointStrc sub_0000000140237840(D2UnitStrc* pUnit);   // 0x0000000140237840
void sub_0000000140347120(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nArg4, int nArg5, int nMode, int nPage, int nBodyLoc, D2PathPointStrc tPosition);   // 0x0000000140347120
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540
void sub_000000014032D800(D2GameStrc* pGame, PLAYERCALLBACK pfnCallback, void* pArg);   // 0x000000014032D800
void sub_00000001402C63D0(D2GameStrc* pGame, D2UnitStrc* pPlayer, void* pArg);   // 0x00000001402C63D0
void sub_0000000140227060(D2UnitStrc* pItem);   // 0x0000000140227060
void sub_00000001402C67E0(D2ClientStrc* pClient, D2UnitStrc* pItem);   // 0x00000001402C67E0

inline int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pUnitData)
        return pItem->pUnitData->dwItemFlags & dwFlag;
    return 0;
}

inline void ITEMS_SetItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int bSet)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pUnitData)
    {
        if (bSet)
            pItem->pUnitData->dwItemFlags |= dwFlag;
        else
            pItem->pUnitData->dwItemFlags &= ~dwFlag;
    }
}

inline int ITEMS_GetInvPage(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pUnitData)
        return pItem->pUnitData->nInvPage;
    return 0xFF;
}

inline int ITEMS_GetBodyLocation(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pUnitData)
        return pItem->pUnitData->nBodyLoc;
    return 0;
}

inline D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer)
{
    if (pPlayer->dwUnitType == 0)
        return pPlayer->pUnitData->pClient;
    return nullptr;
}

inline int UNITS_GetMode(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->mode;
}

inline void UNITS_SetUpdateFlag(D2UnitStrc* pUnit, unsigned int nFlag)
{
    if (pUnit)
        pUnit->secondaryFlags |= nFlag;
}

inline void SUNIT_SetUpdate(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    UNITS_SetUpdateFlag(pUnit, 1);
    if (pUnit->dwUnitType == 0)
        UNITS_SetUpdateFlag(pUnit, 2);
}

inline void SUNIT_AttachSound(D2UnitStrc* pUnit, unsigned short nMode, D2UnitStrc* pTarget)
{
    pUnit->pUpdateTarget = pTarget;
    pUnit->wUpdateMode = nMode;
    sub_0000000140262540(pUnit);
    pUnit->dwFlags |= 0x400;
}

// Marks a worn item as usable again and tells the client; a runeword is also announced, to everyone or to its owner.
// 0x00000001402D2C70
void sub_00000001402D2C70(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, unsigned char bEveryone)
{
    D2ClientStrc* pClient = nullptr;
    if (ITEMS_CheckItemFlag(pItem, 0x10))
        return;
    sub_00000001402D4970(pGame, pItem, pUnit);
    ITEMS_SetItemFlag(pItem, 0x4000, 0);
    const D2PathPointStrc tPosition = sub_0000000140237840(pItem);
    const int nBodyLoc = ITEMS_GetBodyLocation(pItem);
    const int nPage = ITEMS_GetInvPage(pItem);
    sub_0000000140347120(pGame, pUnit, pItem, 1, 0, UNITS_GetMode(pItem), nPage, nBodyLoc, tPosition);
    sub_0000000140262540(pUnit);
    SUNIT_SetUpdate(pUnit);
    SUNIT_AttachSound(pUnit, 6, pUnit);
    if (!ITEMS_CheckItemFlag(pItem, 0x10000000))
        return;
    if (bEveryone)
    {
        if (!pGame)
            return;
        sub_000000014032D800(pGame, sub_00000001402C63D0, pItem);
        sub_0000000140227060(pItem);
        return;
    }
    if (pUnit->dwUnitType == 0)
        pClient = pUnit->pUnitData->pClient;
    sub_00000001402C67E0(pClient, pItem);
}
