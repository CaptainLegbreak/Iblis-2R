#include "D2Assert.h"
// Adapted from D2MOO's ITEMMODS_CanItemHaveRareAffix (MIT).
// Non-original partial views of the proved item/unit/record prefixes.
struct D2UnitStrc {unsigned type,classId;char gap8[0x1B5];unsigned char version;};
struct Unit;
struct Record_140214DE0 {char gap[0x12E];short itemType;char gap130[0x12];unsigned char stackable;};
struct Record_140226B90 {char gap[0x10];unsigned char throwable;};
Record_140214DE0* GetItemRecord(unsigned char,int); // 0x0000000140214DE0
Record_140226B90* GetTypeRecord(unsigned char,int); // 0x0000000140226B90


struct D2RareAffixTxt
{
    unsigned char pad0000[0xe];
    unsigned short wVersion;
    short wIType[7];
    short wEType[4];
};

unsigned short Format(Unit*); // 0x000000014022EFB0
__forceinline unsigned short ITEMS_GetItemFormat(D2UnitStrc*u){return Format(reinterpret_cast<Unit*>(u));}
int ITEMS_CheckItemTypeId(D2UnitStrc* pUnit, int nTargetType);   // 0x000000014022CD00
__forceinline unsigned ITEMS_CheckIfStackable(D2UnitStrc*u){unsigned result=0;if(u&&u->type==4){auto r=GetItemRecord(u->version,u->classId);D2_ASSERT(r);result=r->stackable;}return result;}
// D2R nullable item-type accessor returns -1 when no record, before the real type-table lookup.
__forceinline int ITEMS_IsThrowable(D2UnitStrc*u){int result=0;if(u&&u->type==4){auto r=GetItemRecord(u->version,u->classId);int type=-1;if(r)type=r->itemType;auto tr=GetTypeRecord(u->version,type);if(tr)result=tr->throwable;}return result;}

// Actual Codex ItemMods.cpp1574 early-return body, with D2R accessor/table changes above.
// 0x00000001402874B0
int ITEMMODS_CanItemHaveRareAffix(D2UnitStrc* pItem,const D2RareAffixTxt* pRareAffixTxtRecord){
 if(ITEMS_GetItemFormat(pItem)<100&&(ITEMS_CheckIfStackable(pItem)||ITEMS_IsThrowable(pItem)))return 0;
 if(pRareAffixTxtRecord->wVersion>=100&&ITEMS_GetItemFormat(pItem)<100)return 0;
 for(int i=0;i<4;++i){if(pRareAffixTxtRecord->wEType[i]<=0)break;if(ITEMS_CheckItemTypeId(pItem,pRareAffixTxtRecord->wEType[i]))return 0;}
 for(int i=0;i<7;++i){if(pRareAffixTxtRecord->wIType[i]<=0)break;if(ITEMS_CheckItemTypeId(pItem,pRareAffixTxtRecord->wIType[i]))return 1;}
 return 0;
}
