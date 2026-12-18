// Supported full source: Codex D2Common/ITEMS/ItemMods.cpp1742 ITEMMODS_AddPropertyToItemStatList.
// Current eleven-slot ABI corroborated by exact Prop17/2D22D0 callers; slot2 is retained but semantic identity unknown.
// The Codex reconstruction's explicitly non-original empty debug loop is omitted; no deadcode is introduced.
#include "D2Assert.h"
struct Unit;struct Property;struct StatList;struct StatRecord;
// Non-original read-only prefix view of the real stat-cost record, nValShift at14.
struct Record_1400F94C0 {char prefix[0x14];unsigned char nValShift;};
Record_1400F94C0* GetStatRecord(unsigned char,int); // 0x00000001400F94C0
StatList* ITEMMODS_GetOrCreateStatList(Unit*,Unit*,int,int); // 0x00000001402CD720
int STATLIST_SetStatValue(unsigned char,StatList*,int,int,unsigned short); // 0x0000000140254220
void STATLIST_AddStat(unsigned char,StatList*,int,int,unsigned short); // 0x0000000140254130
int GetBaseStat(StatList*,int,StatRecord*); // 0x0000000140250EA0
inline int STATLIST_GetStatValue(unsigned char version,StatList* list,int stat,unsigned short layer){auto record=GetStatRecord(version,stat);if(!record)return 0;return GetBaseStat(list,(stat<<16)+layer,reinterpret_cast<StatRecord*>(record));}
inline int ITEMMODS_AddPropertyToItemStatList(unsigned char version,void* reserved,Unit* unit,Unit* item,const Property* property,int set,unsigned short stat,unsigned short layer,int value,int state,int flags){
 if(!property)return 0;if(!value)return 0;
 D2_ASSERT(version!=0);
 auto record=GetStatRecord(version,static_cast<short>(stat));if(!record)return 0;
 auto list=ITEMMODS_GetOrCreateStatList(unit,item,state,flags);if(!list)return 0;
 int shifted=value<<record->nValShift;
 if(set){
  STATLIST_SetStatValue(version,list,static_cast<short>(stat),shifted,layer);
  if(stat==58&&!STATLIST_GetStatValue(version,list,326,0))STATLIST_SetStatValue(version,list,326,1,0);
 }else{
  STATLIST_AddStat(version,list,static_cast<short>(stat),shifted,layer);
  if(stat==58)STATLIST_AddStat(version,list,326,1,0);
 }
 return value;
}

struct Unit{int type;int classId;};struct Property{int id,layer,min,max;};
struct Record_14025BCE0{char p[0x110];unsigned char nMaxDam;char p111;unsigned char nMaxMisDam;char p113;unsigned char n2HandMaxDam;};
Record_14025BCE0* sub_000000014025BCE0(unsigned char,unsigned); // 0x000000014025BCE0
int sub_00000001402D1030(void*,int,int); // 0x00000001402D1030
int ITEMSIsA(void*,int); // 0x0000000140273980
int sub_000000014026FA00(Unit*); // 0x000000014026FA00
inline Record_14025BCE0* ItemRecord(unsigned char v,Unit* unit,Unit* item){if(unit&&unit->type==4)return sub_000000014025BCE0(v,unit->classId);return sub_000000014025BCE0(v,item?item->classId:-1);}
// Actual Codex ItemMods.cpp1948 PropertyFunc06(65EE80), dataset-leading retail ABI and current proved itemrecord fields110/112/114.
// 0x00000001402D1990
int sub_00000001402D1990(unsigned char version,int type,Unit* unit,Unit* item,const Property* property,int set,unsigned short stat,int layer,int value,int state,int flags,Unit* target){if(!property)return 0;if(!item||item->type!=4)return 0;auto record=ItemRecord(version,unit,item);if(!record)return 0;if(!value)value=sub_00000001402D1030(item,property->min,property->max);int nStatValue;if(!ITEMSIsA(item,45)||record->nMaxDam||!record->n2HandMaxDam){nStatValue=value;if(record->nMaxDam>0){if(record->nMaxDam+value<=0)nStatValue=-record->nMaxDam;}if(nStatValue)ITEMMODS_AddPropertyToItemStatList(version,nullptr,unit,item,property,set,22,0,nStatValue,state,flags);}if(!ITEMSIsA(item,45)||record->n2HandMaxDam||!record->nMaxDam){nStatValue=value;if(record->n2HandMaxDam>0){if(record->n2HandMaxDam+value<=0)nStatValue=-record->n2HandMaxDam;}if(nStatValue)ITEMMODS_AddPropertyToItemStatList(version,nullptr,unit,item,property,set,24,0,nStatValue,state,flags);}if(!ITEMSIsA(item,45)||sub_000000014026FA00(item)){nStatValue=value;if(record->nMaxMisDam>0){if(record->nMaxMisDam+value<=0)nStatValue=-record->nMaxMisDam;}if(nStatValue)ITEMMODS_AddPropertyToItemStatList(version,nullptr,unit,item,property,set,160,0,nStatValue,state,flags);}return value;}
