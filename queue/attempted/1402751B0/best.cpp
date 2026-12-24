// Full source Items.cpp2705..2735, all ordinary APIs below source-identified and matched.
#include "D2Assert.h"
struct StatList;struct StatRecord;
struct ItemData{int quality;char p04[0x14];unsigned flags;char p1C[0x18];int file;};
struct D2UnitStrc{int dwUnitType;unsigned dwClassId;char p08[8];ItemData*pItemData;char p18[0x70];StatList*stats;char p90[0x12D];unsigned char version;};
struct ItemRecord{char p0[0x142];unsigned char stackable;};
StatRecord*StatCost(unsigned char,int); // 0x00000001400F94C0
int GetTotal(StatList*,int,StatRecord*); // 0x0000000140250F10
ItemRecord*ItemRow(unsigned char,unsigned); // 0x000000014025BCE0
int Sockets(D2UnitStrc*); // 0x0000000140272A50
#define ITEMS_QUALITY_INLINE(p) (((p)&&(p)->dwUnitType==4&&(p)->pItemData)?(p)->pItemData->quality:2)
__forceinline ItemData*GetData(D2UnitStrc*u){if(u&&u->dwUnitType==4)return u->pItemData;return nullptr;}
__forceinline int ITEMS_GetItemQuality(D2UnitStrc*u){if(auto d=GetData(u))return d->quality;return 2;}
__forceinline int ITEMS_GetFileIndex(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->dwUnitType==4);D2_ASSERT(u->pItemData);return u->pItemData->file;}
__forceinline unsigned ITEMS_CheckIfStackable(D2UnitStrc*u){if(u&&u->dwUnitType==4){auto row=ItemRow(u->version,u->dwClassId);D2_ASSERT(row);return row->stackable;}return 0;}
__forceinline int ITEMS_IsEthereal(D2UnitStrc*u){if(auto d=GetData(u))return d->flags&0x400000;return 0;}
__forceinline int ITEMS_IsPlainQuality(int quality){switch(quality){case 0:case 4:case 5:case 6:case 7:case 8:case 9:return 0;}return 1;}
__forceinline int STATLIST_UnitGetStatValue(D2UnitStrc*u,int stat,unsigned short layer){if(!u)return 0;auto p=u->stats;if(!p)return 0;auto r=StatCost(u->version,stat);if(!r)return 0;return GetTotal(p,(stat<<16)|layer,r);}
__forceinline unsigned char ITEMS_GetSockets(D2UnitStrc*u){return(unsigned char)Sockets(u);}

// 0x00000001402751B0
int ITEMS_AreStackablesEqual(D2UnitStrc* pItem1, D2UnitStrc* pItem2)
{
    if ((!pItem1 ? -1 : pItem1->dwClassId) != (!pItem2 ? -1 : pItem2->dwClassId))
    {
        return 0;
    }

    if (ITEMS_QUALITY_INLINE(pItem1) != ITEMS_QUALITY_INLINE(pItem2))
    {
        return 0;
    }

    if (ITEMS_GetFileIndex(pItem1) != ITEMS_GetFileIndex(pItem2)
        || !ITEMS_CheckIfStackable(pItem1)
        || ITEMS_IsEthereal(pItem1) != ITEMS_IsEthereal(pItem2)
        || !ITEMS_IsPlainQuality(ITEMS_GetItemQuality(pItem1))
        || !ITEMS_IsPlainQuality(ITEMS_GetItemQuality(pItem2))
        || STATLIST_UnitGetStatValue(pItem1, 21, 0) != STATLIST_UnitGetStatValue(pItem2, 21, 0)
        || STATLIST_UnitGetStatValue(pItem1, 22, 0) != STATLIST_UnitGetStatValue(pItem2, 22, 0)
        || STATLIST_UnitGetStatValue(pItem1, 23, 0) != STATLIST_UnitGetStatValue(pItem2, 23, 0)
        || STATLIST_UnitGetStatValue(pItem1, 24, 0) != STATLIST_UnitGetStatValue(pItem2, 24, 0)
        || STATLIST_UnitGetStatValue(pItem1, 159, 0) != STATLIST_UnitGetStatValue(pItem2, 159, 0)
        || STATLIST_UnitGetStatValue(pItem1, 160, 0) != STATLIST_UnitGetStatValue(pItem2, 160, 0)
        || (unsigned char)ITEMS_GetSockets(pItem1) > 0
        || (unsigned char)ITEMS_GetSockets(pItem2) > 0)
    {
        return 0;
    }

    return 1;
}
