// iblis: std:c++17
struct Position {int type;int location;unsigned short x;unsigned short y;int mode;};
struct D2ItemDataStrc
{
    char unk0x00[0x14];
    int dwCommandFlags;                     // 0x14
    unsigned int dwItemFlags;               // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x004[0x10 - 0x04];
    D2ItemDataStrc* pItemData;              // 0x010
    char unk0x018[0x128 - 0x18];
    unsigned int secondaryFlags;            // 0x128
};
struct Entry_1402D7610
{
    int nValue;                             // 0x00
    unsigned char nFlag;                    // 0x04
};
// The inventory laid out on its own: which cells are taken, what lies where, and the item sets it holds.
struct Storage
{
    char unk0x0000[0x94];
    unsigned char aCells0[16][16];          // 0x0094
    unsigned char aCells4[16][16];          // 0x0194
    unsigned char aCells3[16][16];          // 0x0294
    char unk0x0394[0x1C80 - 0x394];
    unsigned short nBeltBoxes;              // 0x1C80
    char unk0x1C82[0x2304 - 0x1C82];
    Entry_1402D7610 aEntries[(0x3BF4 - 0x2304) / 8]; // 0x2304
    char unk0x3BF4[4];
    unsigned long long nEntries;            // 0x3BF8
    unsigned short aIds[0x640];             // 0x3C00
    unsigned long long nIds;                // 0x4880
};
struct Unit;

// The place check, kept here as the link saw it: it leaves the last argument's register alone.
inline bool Grid(Position* p) {if(p->type==0 && p->mode==0 && p->x<16 && p->y<16)return true;return false;}
inline bool Low(Position* p) {if(p->type==1 && p->location==255 && (p->mode>=1 && p->mode<=10) && p->y==0 && p->x==p->mode)return true;return false;}
inline bool High(Position* p) {if(p->type==1 && p->location==255 && (p->mode>=11 && p->mode<=12) && p->y==0 && p->x==p->mode)return true;return false;}
// 0x0000000140243450
static __declspec(noinline) bool sub_0000000140243450(Position* p) {
 if(p->type==4) {
  if(p->location==255 && p->mode==0 && p->y==0 && p->x==0)return true;
  return false;
 }
 if(p->type==2) {
  if(p->location==255 && p->mode==0 && p->y==0 && p->x<16)return true;
  return false;
 }
 if(p->location==0)return Grid(p);
 if(p->location==3)return Grid(p);
 if(p->location==4)return Grid(p);
 if(p->mode<11)return Low(p);
 return High(p);
}

struct Context_1402D7C70;
bool sub_00000001402D7C70(Context_1402D7C70* pContext, Position* pPosition, bool bAll);   // 0x00000001402D7C70
void** sub_00000001402D77D0(Storage* self, Position* position);   // 0x00000001402D77D0
bool sub_00000001402D62F0(Storage* pInventory, D2UnitStrc* pItem, Position* pPlace);   // 0x00000001402D62F0
// iblis: differs the same objects under the type names this unit uses
bool sub_00000001402D6BF0(Storage* pInventory, D2UnitStrc* pItem);   // 0x00000001402D6BF0
int ITEMS_GetBaseCode(D2UnitStrc* pUnit);   // 0x00000001402275A0
void sub_00000001402D7610(D2UnitStrc* pUnit, unsigned short* pIds, unsigned long long* pIdCount,
                          Entry_1402D7610* pEntries, unsigned long long* pEntryCount);   // 0x00000001402D7610
void sub_00000001402439F0(D2UnitStrc* item, Position* pos, unsigned char grid[][16]);   // 0x00000001402439F0
// iblis: differs the same objects under the type names this unit uses

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem)
{
    if (!pItem || UNITS_GetUnitType(pItem) != 4)
        return nullptr;
    return pItem->pItemData;
}

inline int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag)
{
    if (!pItem || UNITS_GetUnitType(pItem) != 4)
        return 0;
    D2ItemDataStrc* pItemData = pItem->pItemData;
    if (!pItemData)
        return 0;
    return pItemData->dwItemFlags & dwFlag;
}

inline int ITEMS_CheckCommandFlag(D2UnitStrc* pItem, int dwFlag)
{
    if (!pItem || UNITS_GetUnitType(pItem) != 4)
        return 0;
    D2ItemDataStrc* pItemData = pItem->pItemData;
    if (!pItemData)
        return 0;
    return pItemData->dwCommandFlags & dwFlag;
}

inline int UNITS_CheckSecondaryFlag(D2UnitStrc* pUnit, unsigned int nFlag)
{
    if (!pUnit)
        return 0;
    return (pUnit->secondaryFlags & nFlag) != 0;
}

// Puts an item into the layout at a position, when it may lie there and the place is free.
// 0x00000001402D6490
bool sub_00000001402D6490(Storage* pInventory, D2UnitStrc* pItem, Position* pPosition, bool bAll)
{
    if (ITEMS_CheckCommandFlag(pItem, -1) || ITEMS_CheckItemFlag(pItem, 0x2E9) || UNITS_CheckSecondaryFlag(pItem, 4) || UNITS_CheckSecondaryFlag(pItem, 0x10))
        return false;
    if (!sub_0000000140243450(pPosition))
        return false;
    if (!sub_00000001402D7C70((Context_1402D7C70*)pInventory, pPosition, bAll))
        return false;
    void** ppPlace = sub_00000001402D77D0(pInventory, pPosition);
    if (*ppPlace)
        return false;
    if (!sub_00000001402D62F0(pInventory, pItem, pPosition))
        return false;
    if (!sub_00000001402D6BF0(pInventory, pItem))
        return false;
    if (ITEMS_GetBaseCode(pItem) == ' xob' && sub_00000001402D7C70((Context_1402D7C70*)pInventory, pPosition, false))
        ++pInventory->nBeltBoxes;
    sub_00000001402D7610(pItem, pInventory->aIds, &pInventory->nIds, pInventory->aEntries, &pInventory->nEntries);
    if (pPosition->location == 3)
        sub_00000001402439F0(pItem, pPosition, pInventory->aCells3);
    else if (pPosition->location == 0)
        sub_00000001402439F0(pItem, pPosition, pInventory->aCells0);
    else if (pPosition->location != 0xFF)
        sub_00000001402439F0(pItem, pPosition, pInventory->aCells4);
    *ppPlace = pItem;
    return true;
}
