// 0x0000000140441FC0  Source/D2Game/Items/Items.cpp
// Adapted from Iblis-Codex ITEMS_RollDropSockets (1.14d): gives a dropped socketable item its sockets, a third of
// the time or when the drop asks for them, at most 3/4/6 by difficulty. D2R adds a debug override
// (0x142AA6A78): when set, every such item is socketed with at least that many sockets.
struct D2UnitStrc;
struct D2SeedStrc;

struct D2GameStrc
{
    char _unk0x00[0x104];
    unsigned char nDifficulty;                       // +0x104
};

struct D2ItemGenStrc
{
    char _unk0x00[0x54];
    unsigned int dwFlags1;                           // +0x54
    char _unk0x58[0x68];
    unsigned int dwFlags2;                           // +0xC0
};

extern int g_0000000142AA6A78;   // 0x0000000142AA6A78

int ITEMS_GetItemQuality(D2UnitStrc* pItem);   // 0x000000014036CF60
int ITEMS_CheckIfSocketable(D2UnitStrc* pItem);   // 0x0000000140373610
unsigned int ITEMS_CheckIfStackable(D2UnitStrc* pUnit);   // 0x0000000140374660
unsigned char ITEMS_GetMaxSockets(D2UnitStrc* pItem);   // 0x000000014036EAD0
unsigned short ITEMS_GetItemFormat(D2UnitStrc* pItem);   // 0x00000001403730D0
int ITEMS_CheckItemTypeId(D2UnitStrc* pUnit, int nTargetType);   // 0x0000000140373890
D2SeedStrc* ITEMS_GetItemSeed(D2UnitStrc* pItem);   // 0x000000014036CC80
int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax);   // 0x0000000140153B00
void ITEMS_SetItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int bSet);   // 0x000000014036D8F0
int sub_000000014036CEF0(D2UnitStrc* pItem);   // 0x000000014036CEF0
void sub_0000000140375560(D2UnitStrc* pItem, int nSockets);   // 0x0000000140375560

// 0x0000000140441FC0
void ITEMS_RollDropSockets(D2GameStrc* pGame, D2UnitStrc* pItem, D2ItemGenStrc* pItemDrop)
{
    if (ITEMS_GetItemQuality(pItem) < 2)
    {
        return;
    }

    if (!ITEMS_CheckIfSocketable(pItem))
    {
        return;
    }

    if (ITEMS_CheckIfStackable(pItem))
    {
        return;
    }

    if (!ITEMS_GetMaxSockets(pItem))
    {
        return;
    }

    unsigned int nMaxSockets = ITEMS_GetMaxSockets(pItem);
    switch (pGame->nDifficulty)
    {
    case 0:
        nMaxSockets = nMaxSockets < 3 ? nMaxSockets : 3;
        break;
    case 1:
        nMaxSockets = nMaxSockets < 4 ? nMaxSockets : 4;
        break;
    case 2:
        nMaxSockets = nMaxSockets < 6 ? nMaxSockets : 6;
        break;
    }

    if (!nMaxSockets)
    {
        return;
    }

    if (ITEMS_GetItemFormat(pItem) < 100 && ITEMS_CheckItemTypeId(pItem, 3))
    {
        return;
    }

    if (g_0000000142AA6A78)
    {
        SEED_RollLimitedRandomNumber(ITEMS_GetItemSeed(pItem), 100);
        ITEMS_SetItemFlag(pItem, 0x800, 1);
        int nSockets;
        if (ITEMS_GetItemFormat(pItem) >= 1)
        {
            nSockets = sub_000000014036CEF0(pItem) % nMaxSockets + 1;
        }
        else
        {
            if (nMaxSockets > 3)
            {
                nMaxSockets = 3;
            }

            if (ITEMS_CheckItemTypeId(pItem, 37) && nMaxSockets > 2)
            {
                nMaxSockets = 2;
            }

            nSockets = nMaxSockets;
        }

        if (nSockets < g_0000000142AA6A78)
        {
            nSockets = g_0000000142AA6A78 < static_cast<int>(nMaxSockets) ? g_0000000142AA6A78 : nMaxSockets;
        }

        sub_0000000140375560(pItem, nSockets);
    }
    else
    {
        int nChance = SEED_RollLimitedRandomNumber(ITEMS_GetItemSeed(pItem), 100);
        if (pItemDrop->dwFlags2 & 8)
        {
            return;
        }

        if (pItemDrop->dwFlags2 & 0x10)
        {
            nChance = 0;
        }

        if ((pItemDrop->dwFlags1 & 0x800) || nChance < 33)
        {
            ITEMS_SetItemFlag(pItem, 0x800, 1);
            int nSockets;
            if (ITEMS_GetItemFormat(pItem) >= 1)
            {
                nSockets = sub_000000014036CEF0(pItem) % nMaxSockets + 1;
            }
            else
            {
                if (nMaxSockets > 3)
                {
                    nMaxSockets = 3;
                }

                if (ITEMS_CheckItemTypeId(pItem, 37) && nMaxSockets > 2)
                {
                    nMaxSockets = 2;
                }

                nSockets = nMaxSockets;
            }

            sub_0000000140375560(pItem, nSockets);
        }
    }
}
