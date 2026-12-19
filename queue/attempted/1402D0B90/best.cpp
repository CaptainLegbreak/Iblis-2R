#include "D2Assert.h"
// Adapted from D2MOO's ITEMMODS_CanItemHaveRareAffix (MIT).
// Non-original partial views of the proved item/unit/record prefixes.
struct D2UnitStrc {unsigned type,classId;char gap8[0x1B5];unsigned char version;};
struct Unit;
struct Record_14025BCE0 {char gap[0x12E];short itemType;char gap130[0x12];unsigned char stackable;char gap143[4];unsigned char socketable;};
struct Record_14026DAD0 {char gap[0x10];unsigned char throwable;};
Record_14025BCE0* GetItemRecord(unsigned char,int); // 0x000000014025BCE0
Record_14026DAD0* GetTypeRecord(unsigned char,int); // 0x000000014026DAD0


unsigned short Format(Unit*); // 0x0000000140275C80
inline unsigned short ITEMS_GetItemFormat(D2UnitStrc*u){return Format(reinterpret_cast<Unit*>(u));}
int ITEMS_CheckItemTypeId(D2UnitStrc* pUnit, int nTargetType);   // 0x0000000140273980
inline int UnitType(D2UnitStrc*u){D2_ASSERT(u);if(u)return (int)u->type;return 6;}
inline int ItemType(D2UnitStrc*u){D2_ASSERT(u);if(UnitType(u)!=4)return 0;auto r=GetItemRecord(u->version,u->classId);int type=-1;if(r)type=r->itemType;return type;}
inline int ThrowableFlag(const Record_14026DAD0*r){if(!r)return 0;return r->throwable;}
inline unsigned ITEMS_CheckIfStackable(D2UnitStrc*u){if(u&&UnitType(u)==4){auto r=GetItemRecord(u->version,u->classId);D2_ASSERT(r);return r->stackable;}return 0;}
// D2R nullable item-type accessor returns -1 when no record, before the real type-table lookup.
inline int ITEMS_IsThrowable(D2UnitStrc*u){int result=0;if(u&&UnitType(u)==4){auto record=GetTypeRecord(u->version,ItemType(u));if(record)result=record->throwable;}return result;}


unsigned char MaxSockets(Unit*); // 0x140272940
// Canonical MaxSockets is declared on its complete submitted unit; projected ABI view only.
inline int ITEMS_CheckIfSocketable(D2UnitStrc*u){int result=0;if(u&&UnitType(u)==4){auto record=GetItemRecord(u->version,u->classId);if(record)result=record->socketable;}return result;}
struct D2PropertyCodeStrc{short nIndex;unsigned short nType;};
struct D2PropertyStrc{union{struct{short nProperty;short nPropertyHigh;};int nPropertyCode;D2PropertyCodeStrc code;};int nLayer,nMin,nMax;};
struct D2MagicAffixTxt{char unknown[0x24];D2PropertyStrc properties[1];char unknown34[0x6A-0x34];short wIType[7];short wEType[5];};
struct D2PropertiesTxt{short nCode;unsigned char nSet[7],pad9;unsigned short wVal[7];unsigned char nFunc[7],pad1F;unsigned short wStat[7];short nType;};
struct D2DataTablesStrc{char pad[0x278];D2PropertiesTxt* pPropertiesTxt;unsigned long long nPropertiesTxtRecordCount;};
struct D2DataTablesSlotStrc{D2DataTablesStrc* pDataTables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x1401E14C40
inline unsigned char UNITS_GetDataSet(const D2UnitStrc*u){if(!u)return 0;return u->version;}
// Actual full source property code helper used by exact562B ITEMMODS dispatcher2D3CD0.
inline const D2PropertiesTxt* DATATBLS_GetPropertiesTxtRecord(unsigned char v,D2PropertyCodeStrc code){if(code.nType)return nullptr;D2_ASSERT(v>=1&&v<=3);int id=code.nIndex;auto t=g_aDataTables[v].pDataTables;if(id>=0&&static_cast<unsigned long long>(id)<t->nPropertiesTxtRecordCount)return &t->pPropertiesTxt[id];return nullptr;}
// Full positive primary Codex ItemMods.cpp1524 and verified93847 source1403D4220, socket/maxsocket+property194 gate.
// 0x1402D0B90
int ITEMMODS_CanItemHaveMagicAffix(D2UnitStrc*item,const D2MagicAffixTxt*affix){
 if(ITEMS_GetItemFormat(item)<100&&(ITEMS_CheckIfStackable(item)||ITEMS_IsThrowable(item)))return 0;
 if(!(ITEMS_CheckIfSocketable(item)&&MaxSockets(reinterpret_cast<Unit*>(item)))){
 auto property=&affix->properties[0];
 if(property&&property->nProperty>=0){
 if(property->nPropertyHigh)return 0;
 const auto code=property->code;
 const auto version=UNITS_GetDataSet(item);
 auto record=DATATBLS_GetPropertiesTxtRecord(version,code);
 if(!record||record->wStat[0]==194)return 0;
 }
 }
 for(int i=0;i<5;++i){if(affix->wEType[i]<=0)break;if(ITEMS_CheckItemTypeId(item,affix->wEType[i]))return 0;}
 for(int i=0;i<7;++i){if(affix->wIType[i]<=0)break;if(ITEMS_CheckItemTypeId(item,affix->wIType[i]))return 1;}
 return 0;
}
