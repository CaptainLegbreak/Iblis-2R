// iblis: std:c++17
#include <optional>

struct ItemData
{
    char unk0x00[0x55];
    unsigned char page;                     // 0x55
};
struct Unit
{
    int type;                               // 0x00
    char pad04[0x10 - 0x04];
    ItemData* pItemData;                    // 0x10
};
struct Header_14016FB60
{
    unsigned int nMagic;                    // 0x00
    char pad04[0x3C];
    Unit* pObject;                          // 0x40
};
struct Position_1401F4BA0
{
    int nX;
    int nY;
};

extern int g_PlayerIndex; // 0x0000000141EBE5EC
Unit* sub_0000000140073B10(int nId); // 0x0000000140073B10
void* GetPlayerData(Unit*); // 0x14027D6D0
bool sub_00000001401A3C90(Unit* pUnit); // 0x00000001401A3C90
void* sub_0000000140167BE0(Unit* pItem, bool b);   // 0x0000000140167BE0
// iblis: differs its result is tested here
bool sub_000000014016B660(Unit* pItem, Unit* pTarget, unsigned char nAction, unsigned char nPage, bool bFlag, const std::optional<Position_1401F4BA0>& tPosition);   // 0x000000014016B660
// iblis: differs its result is tested here
extern void* g_0000000141721928[];   // 0x0000000141721928
void sub_0000000140167580(void** pObject);   // 0x0000000140167580

inline Unit* GetObject_14016FB60(Unit* pPlayer)
{
    Header_14016FB60* pHeader = static_cast<Header_14016FB60*>(GetPlayerData(pPlayer));
    if (!pHeader)
        return nullptr;
    if (pHeader->nMagic != 0x1020304)
        return nullptr;
    return pHeader->pObject;
}

inline unsigned char GetPage_1401F4BA0(const Unit* pItem)
{
    if (pItem->type == 4 && pItem->pItemData)
        return pItem->pItemData->page;
    return 0xFF;
}

// Moves the item held on the cursor to the target (0xFF drops it); on success runs the follow-up with a
// default object, otherwise calls 0x1401A3C90 on the item again.
// 0x00000001401F6C70
void sub_00000001401F6C70(void* pUnused, void* pUnused2, unsigned char nTarget)
{
    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    if (!pPlayer)
        return;
    Unit* pItem = GetObject_14016FB60(pPlayer);
    if (!pItem || !sub_00000001401A3C90(pItem))
        return;
    bool bDone;
    if (nTarget == 0xFF)
        bDone = sub_0000000140167BE0(pItem, false) != nullptr;
    else
        bDone = sub_000000014016B660(pItem, sub_0000000140073B10(g_PlayerIndex), nTarget, GetPage_1401F4BA0(pItem), false, std::nullopt);
    if (bDone)
    {
        void* pObject = g_0000000141721928;
        sub_0000000140167580(&pObject);
        return;
    }
    sub_00000001401A3C90(pItem);
}
