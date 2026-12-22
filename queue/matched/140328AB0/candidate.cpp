#include "D2Assert.h"
#include <cstring>

struct D2SeedStrc
{
    unsigned int nLowSeed;           // 0x00
    unsigned int nHighSeed;          // 0x04
};

struct ItemData
{
    int quality;                     // 0x00
    D2SeedStrc tSeed;                // 0x04
    int nUnk0C;                      // 0x0C
    unsigned int dwStartSeed;        // 0x10
    int nUnk14;                      // 0x14
    unsigned int flags;              // 0x18
    unsigned char aUnk1C[0x24];
    unsigned short nWord40;          // 0x40
};

struct Unit
{
    int type;                        // 0x00
    int classId;                     // 0x04
    unsigned char aUnk08[8];
    ItemData* data;                  // 0x10
    unsigned char aUnk18[0x1A5];
    unsigned char tableIndex;        // 0x1BD
};

struct Record_14025BCE0
{
    unsigned char aUnk000[0x142];
    unsigned char nQuest;            // 0x142
    unsigned char aUnk143[4];
    unsigned char hasInventory;      // 0x147
};

struct D2GameStrc
{
    unsigned char aUnk00[0x104];
    unsigned char nSlot;       // 0x104
};

// How the item was dropped.
struct ItemDrop_140328AB0
{
    unsigned char aUnk00[0x54];
    unsigned int dwItemFlags;        // 0x54
    unsigned char aUnk58[0x68];
    unsigned int dwFlags;            // 0xC0
};

Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
unsigned char sub_0000000140272940(Unit* item);   // 0x0000000140272940
unsigned short sub_0000000140275C80(Unit* item);   // 0x0000000140275C80
int IsA(void* pItem, int nType);   // 0x0000000140273980
void sub_0000000140272AF0(Unit* pItem, int nSockets);   // 0x0000000140272AF0

inline int GetItemQuality(Unit* pItem)
{
    if (!pItem->data)
        return 2;
    return pItem->data->quality;
}
inline int HasInventory(Unit* pItem)
{
    Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->tableIndex, pItem->classId);
    if (!pRecord)
        return 0;
    return pRecord->hasInventory;
}
inline bool IsQuestItem(Unit* pItem)
{
    if (pItem->type != 4)
        return false;
    Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->tableIndex, pItem->classId);
    D2_ASSERT(pRecord);
    return pRecord->nQuest != 0;
}
inline D2SeedStrc* GetItemSeed(Unit* pItem)
{
    if (pItem->type != 4)
        return nullptr;
    if (ItemData* pData = pItem->data)
        return &pData->tSeed;
    return nullptr;
}
inline unsigned long long RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long nNext = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = (unsigned int)nNext;
    pSeed->nHighSeed = (unsigned int)(nNext >> 32);
    return nNext;
}
inline unsigned int RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if (nMax & (nMax - 1))
        return (unsigned int)RollRandomNumber(pSeed) % nMax;
    return (unsigned int)RollRandomNumber(pSeed) & (nMax - 1);
}
inline void AddItemFlags(Unit* pItem, unsigned int dwFlags)
{
    if (pItem->type == 4 && pItem->data)
        pItem->data->flags |= dwFlags;
}
inline unsigned short GetItemFormat(Unit* pItem)
{
    D2_ASSERT(pItem->type == 4);
    D2_ASSERT(pItem->data);
    return pItem->data->nWord40;
}
inline unsigned int Min(unsigned int a, unsigned int b) { return a < b ? a : b; }

// Gives a newly dropped item its sockets: one time in three, unless the drop asks for them or rules them out.
// 0x0000000140328AB0
void sub_0000000140328AB0(D2GameStrc* pGame, Unit* pItem, ItemDrop_140328AB0* pDrop)
{
    if (!pItem || pItem->type != 4)
        return;
    if (GetItemQuality(pItem) < 2)
        return;
    // Non-original: the compare through memory keeps the flag as a value, as the original does.
    const int nHas = HasInventory(pItem), nNone = 0;
    if (memcmp(&nHas, &nNone, 4) == 0)
        return;
    if (IsQuestItem(pItem))
        return;
    if (!sub_0000000140272940(pItem))
        return;
    unsigned int nSockets = sub_0000000140272940(pItem);
    switch (pGame->nSlot)
    {
    case 0:
        nSockets = Min(nSockets, 3);
        break;
    case 1:
        nSockets = Min(nSockets, 4);
        break;
    case 2:
        nSockets = Min(nSockets, 6);
        break;
    }
    if (!nSockets)
        return;
    if (sub_0000000140275C80(pItem) < 100 && IsA(pItem, 3))
        return;
    int nRoll = (unsigned int)RollRandomNumber(GetItemSeed(pItem)) % 100;
    if (pDrop->dwFlags & 8)
        return;
    if (pDrop->dwFlags & 0x10)
        nRoll = 0;
    if (!(pDrop->dwItemFlags & 0x800) && nRoll >= 33)
        return;
    AddItemFlags(pItem, 0x800);
    if (GetItemFormat(pItem) >= 1)
    {
        nSockets = pItem->data->dwStartSeed % nSockets + 1;
    }
    else
    {
        nSockets = nSockets > 3 ? 3 : nSockets;
        if (IsA(pItem, 0x25))
            nSockets = nSockets > 2 ? 2 : nSockets;
    }
    sub_0000000140272AF0(pItem, nSockets);
}
