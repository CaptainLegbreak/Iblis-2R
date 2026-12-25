// iblis: std:c++17
#include "D2Assert.h"
struct sub_0000000140746EF0_Client
{
    char unk0x00[0x58];                                              // +0x00
    unsigned int (*pGetUser)();                                      // +0x58
    char unk0x60[0x20];                                              // +0x60
    void (*pRelease)(void* pObject);                                 // +0x80
    char unk0x88[0x8];                                               // +0x88
    void* (*pFindInterface)(void* pUser, const char* szVersion);     // +0x90
};

typedef sub_0000000140746EF0_Client* sub_0000000140746EF0_ClientPtr;
extern sub_0000000140746EF0_ClientPtr g_0000000141E51BB0;   // 0x0000000141E51BB0

extern char g_000000014189CDE8[];   // 0x000000014189CDE8
struct Context_1401203D0;
extern Context_1401203D0 g_000000014189CDF8;   // 0x000000014189CDF8
extern bool g_0000000141DD23A9;   // 0x0000000141DD23A9
extern unsigned char g_0000000141DD23AA;   // 0x0000000141DD23AA
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
struct D2UnitStrc;
struct Unit;
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
int sub_0000000140227820(D2UnitStrc* pItem);   // 0x0000000140227820
struct Unit_140236970;
void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970
struct Record_140214DE0
{
    char pad000[0x12E];
    short wType;                            // 0x12E
};
Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140214DE0
void sub_000000014007F3F0(int nUnused, unsigned char nKind, unsigned long long nValue);   // 0x000000014007F3F0
struct Item_14007F9D0;
struct ItemLinks_14007F9D0
{
    char pad00[0x10];
    Item_14007F9D0* pNext;                   // 0x10
};
struct ItemData_14007F9D0
{
    char pad00[0x55];
    unsigned char nPage;                    // 0x55
    char pad56[0xA0 - 0x56];
    ItemLinks_14007F9D0 tLinks;              // 0xA0
};
struct Item_14007F9D0
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int dwUnitId;                           // 0x008
    int mode;                               // 0x00C
    ItemData_14007F9D0* pItemData;           // 0x010
    char pad018[0x1BD - 0x18];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct Inventory_14007F9D0
{
    int nMagic;                             // 0x00
    char pad04[0x0C];
    Item_14007F9D0* pFirstItem;              // 0x10
};
inline void** GetInterfaceSlot_14007F9D0()
{
    if (g_0000000141E51BB0)
        return ((void** (*)(void*))g_0000000141E51BB0->pRelease)(g_000000014189CDE8);
    return ((void**)&g_000000014189CDF8);
}
inline Item_14007F9D0* GetFirstItem_14007F9D0(Inventory_14007F9D0* pInventory)
{
    return pInventory && pInventory->nMagic == 0x1020304 ? pInventory->pFirstItem : nullptr;
}
inline int GetItemType_14007F9D0(Item_14007F9D0* pItem)
{
    Record_140214DE0* pRecord = sub_0000000140214DE0(pItem->nItemsTxtVersion, pItem->dwClassId);
    D2_ASSERT(pRecord);
    return pRecord->wType;
}
inline ItemData_14007F9D0* GetData_14007F9D0(Item_14007F9D0* pItem)
{
    if (pItem && pItem->dwUnitType == 4) return pItem->pItemData; return nullptr;

}
inline unsigned char GetPage_14007F9D0(Item_14007F9D0* pItem)
{
    ItemData_14007F9D0* pData = GetData_14007F9D0(pItem);
    return pData ? pData->nPage : 0;
}
inline ItemLinks_14007F9D0* GetLinks(Item_14007F9D0* p) { ItemData_14007F9D0* d = GetData_14007F9D0(p); if (!d) return nullptr; return &d->tLinks; }
inline ItemLinks_14007F9D0* GetLinks2(Item_14007F9D0* p) { if (p->dwUnitType != 4 || !p->pItemData) return nullptr; return &p->pItemData->tLinks; }
inline ItemLinks_14007F9D0* GetLinks3(Item_14007F9D0* p) { if (p->dwUnitType != 4) return nullptr; if (!p->pItemData) return nullptr; return &p->pItemData->tLinks; }
inline Item_14007F9D0* GetNext_14007F9D0(Item_14007F9D0* pItem)
{
    if (pItem->dwUnitType != 4) return nullptr; ItemData_14007F9D0* pData = pItem->pItemData; if (!pData) return nullptr; ItemLinks_14007F9D0* pLinks = &pData->tLinks; return pLinks ? pLinks->pNext : nullptr;
}

inline bool IsCarried_14007F9D0(ItemData_14007F9D0* pData)
{
    return pData && !(pData->nPage & 0xFB);
}

inline int GetPage2(Item_14007F9D0* p) { ItemData_14007F9D0* d = GetData_14007F9D0(p); return d ? d->nPage : -1; }
inline bool IsC2(Item_14007F9D0* p) { ItemData_14007F9D0* d = GetData_14007F9D0(p); if (!d) return false; switch (d->nPage) { case 0: case 4: return true; } return false; }
inline bool IsC3(Item_14007F9D0* p) { if (p->dwUnitType != 4) return false; if (!p->pItemData) return false; return p->pItemData->nPage == 0 || p->pItemData->nPage == 4; }
inline int IsC4(Item_14007F9D0* p) { ItemData_14007F9D0* d = GetData_14007F9D0(p); if (d) return d->nPage == 0 || d->nPage == 4; return 0; }
inline int IsC5(Item_14007F9D0* p) { int n = GetPage2(p); return n == 0 || n == 4; }
// Reports how many items of kind 7 the player carries when one more of them came in.
// 0x000000014007F9D0
void sub_000000014007F9D0(int nPlayer, D2UnitStrc* pItem)
{
    if (!*GetInterfaceSlot_14007F9D0())
        return;
    if (!g_0000000141DD23AA || !(*(unsigned char*)&g_0000000141DD23A9))
        return;
    if (!pItem || sub_0000000140227820(pItem) != 7)
        return;
    Inventory_14007F9D0* pInventory = static_cast<Inventory_14007F9D0*>(sub_0000000140236970(reinterpret_cast<Unit_140236970*>(sub_000000014006B290(nPlayer))));
    if (!pInventory)
        return;
    unsigned long long nCount = 0;
    for (Item_14007F9D0* pNow = GetFirstItem_14007F9D0(pInventory); pNow && pNow->dwUnitType == 4; pNow = GetNext_14007F9D0(pNow))
    {
        if (GetItemType_14007F9D0(pNow) == 7 && !pNow->mode && !!IsCarried_14007F9D0(GetData_14007F9D0(pNow)))
            ++nCount;
    }
    int nUnread;
    sub_000000014007F3F0(nUnread, 0x20, nCount);
}
