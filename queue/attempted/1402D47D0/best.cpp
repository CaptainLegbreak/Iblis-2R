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
    char unk0x18[0x128 - 0x18];
    unsigned int dwFlags;                   // 0x128
};

struct D2PathPointStrc
{
    unsigned short nX;                      // 0x00
    unsigned short nY;                      // 0x02
};

int sub_000000014020FB70(Unit* unit);   // 0x000000014020FB70
void sub_000000014020E5D0(Unit* p, int stat, int value, unsigned short layer);   // 0x000000014020E5D0
void sub_00000001403122E0(D2ClientStrc* pClient, D2UnitStrc* pItem, unsigned int nOwnerId, int nStat, int nValue, unsigned short nLayer);   // 0x00000001403122E0
void sub_00000001402D1B50(Game* game, Unit* owner, Unit* item);   // 0x00000001402D1B50
void sub_00000001402D2280(D2GameStrc* pGame, D2UnitStrc* pUnit, int nUnused);   // 0x00000001402D2280
void sub_0000000140262540(D2UnitStrc* unit);   // 0x0000000140262540
D2PathPointStrc sub_0000000140237840(D2UnitStrc* pUnit);   // 0x0000000140237840
void sub_0000000140347120(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nEvent, int nParam, int nMode, int nPage, int nBodyLoc, D2PathPointStrc tPoint);   // 0x0000000140347120
void sub_000000014020F6F0(D2UnitStrc* u);   // 0x000000014020F6F0
void sub_00000001402CFC20(D2UnitStrc* pUnit);   // 0x00000001402CFC20

inline void ITEMS_ClearItemFlag(D2UnitStrc* pItem, unsigned int nFlag)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        pItem->pItemData->dwItemFlags &= ~nFlag;
}

inline D2ClientStrc* UNITS_GetClient(D2UnitStrc* pUnit)
{
    D2ClientStrc* pClient = nullptr;
    if (pUnit && pUnit->dwUnitType == 0)
        pClient = pUnit->pPlayerData->pClient;
    return pClient;
}

inline void UNITS_RefreshInventory(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return;
    pUnit->dwFlags |= 1;
    if (pUnit->dwUnitType == 0)
        pUnit->dwFlags |= 2;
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

// D2GAME_RepairBrokenItem (Iblis-Codex): makes a broken item whole again, with its durability full, and brings the
// owner's stats and skills up to date.
// 0x00000001402D47D0
void sub_00000001402D47D0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
    ITEMS_ClearItemFlag(pItem, 0x100);
    const int nMaxDurability = sub_000000014020FB70((Unit*)pItem);
    if (nMaxDurability > 0)
    {
        D2ClientStrc* pClient = UNITS_GetClient(pUnit);
        sub_000000014020E5D0((Unit*)pItem, 72, nMaxDurability, 0);
        if (pClient)
            sub_00000001403122E0(pClient, pItem, 0, 72, nMaxDurability, 0);   // the original owner id isn't known: the callee ignores it
    }
    sub_00000001402D1B50((Game*)pGame, (Unit*)pUnit, (Unit*)pItem);
    sub_00000001402D2280(pGame, pUnit, 0);
    sub_0000000140262540(pUnit);
    UNITS_RefreshInventory(pUnit);
    sub_0000000140347120(pGame, pUnit, pItem, 0x200, 0, UNITS_GetAnimMode(pItem), ITEMS_GetInvPage(pItem), ITEMS_GetBodyLocation(pItem), sub_0000000140237840(pItem));
    sub_000000014020F6F0(pUnit);
    sub_00000001402CFC20(pUnit);
}
