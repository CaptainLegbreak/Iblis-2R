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
struct Header_140141620
{
    unsigned int nMagic;                    // 0x00
    char pad04[0x3C];
    Unit* pObject;                          // 0x40
};
struct Position_1401B23C0
{
    int nX;
    int nY;
};

extern int g_PlayerIndex; // 0x0000000141DD2314
Unit* sub_000000014006B290(int nId); // 0x000000014006B290
void* GetPlayerData(Unit*); // 0x140236970
bool sub_0000000140166540(Unit* pUnit); // 0x0000000140166540
void* sub_00000001401396C0(Unit* pItem, bool b);   // 0x00000001401396C0
// iblis: differs its result is tested here
bool sub_000000014013D2A0(Unit* pItem, Unit* pTarget, unsigned char nAction, unsigned char nPage, bool bFlag, const std::optional<Position_1401B23C0>& tPosition);   // 0x000000014013D2A0
// iblis: differs its result is tested here
extern void* g_00000001416356D8[];   // 0x00000001416356D8
void sub_00000001401390A0(void** pObject);   // 0x00000001401390A0

inline Unit* GetObject_140141620(Unit* pPlayer)
{
    Header_140141620* pHeader = static_cast<Header_140141620*>(GetPlayerData(pPlayer));
    if (!pHeader)
        return nullptr;
    if (pHeader->nMagic != 0x1020304)
        return nullptr;
    return pHeader->pObject;
}

inline unsigned char GetPage_1401B23C0(const Unit* pItem)
{
    if (pItem->type == 4 && pItem->pItemData)
        return pItem->pItemData->page;
    return 0xFF;
}

// Moves the item held on the cursor to the target (0xFF drops it); on success runs the follow-up with a
// default object, otherwise calls 0x140166540 on the item again.
// 0x00000001401B4130
void sub_00000001401B4130(void* pUnused, void* pUnused2, unsigned char nTarget)
{
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (!pPlayer)
        return;
    Unit* pItem = GetObject_140141620(pPlayer);
    if (!pItem || !sub_0000000140166540(pItem))
        return;
    bool bDone;
    if (nTarget == 0xFF)
        bDone = sub_00000001401396C0(pItem, false) != nullptr;
    else
        bDone = sub_000000014013D2A0(pItem, sub_000000014006B290(g_PlayerIndex), nTarget, GetPage_1401B23C0(pItem), false, std::nullopt);
    if (bDone)
    {
        void* pObject = g_00000001416356D8;
        sub_00000001401390A0(&pObject);
        return;
    }
    sub_0000000140166540(pItem);
}
