// Source: supported Codex D2Common/ITEMS/ItemMods.cpp2313 (0065F6A0), PropertyFunc19.
// Identity corroborated by actual source37-entry table and exact ordinary retail table index19, then full current flow.
#include "D2Assert.h"
struct Unit;struct StatList;struct Property {int id,layer,min,max;};
struct D2SeedStrc {unsigned low,high;};
struct ItemData {int quality;D2SeedStrc seed;char gapc[0x2c];int level;};
struct ItemView {unsigned type;char gap4[0xc];ItemData* data;};
struct Record_1401B7560;
struct D2DataTablesStrc {char gap[0x11e8];Record_1401B7560* pRecords_11E8;unsigned long long nRecords_11F0;char gap11f8[0x2f8];int skillShift;unsigned short skillMask;};
struct D2DataTablesSlotStrc {D2DataTablesStrc* pDataTables;void* pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// Non-original partial read-only view of proved charged-skill table fields.

__forceinline D2DataTablesStrc* Tables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].pDataTables;}
inline int SkillsCount(unsigned char version){return static_cast<int>(Tables(version)->nRecords_11F0);}
struct Record_1401B7560 {char gap[0x184];short nValue;char gap186[0x8e];short nRequiredLevel;char gap216[0xd6];};
Record_1401B7560* GetSkillRecord(unsigned char,int); // 0x000000014006CD90
int SkillMaxLevel(unsigned char,int); // 0x00000001401B7560
StatList* ITEMMODS_GetOrCreateStatList(Unit*,Unit*,int,int); // 0x00000001402CD720
int STATLIST_SetStatValue(unsigned char,StatList*,int,int,unsigned short); // 0x0000000140254220
inline int RequiredLevel(unsigned char version,int skill){auto record=GetSkillRecord(version,skill);int result=0x7fffffff;if(record)result=record->nRequiredLevel;return result;}
inline ItemData* ITEMS_GetItemData(Unit*unit){auto u=reinterpret_cast<ItemView*>(unit);if(u&&u->type==4)return u->data;return nullptr;}
inline int ITEMS_GetItemLevel(Unit*u){if(auto data=ITEMS_GetItemData(u)){if(data->level<1)data->level=1;return data->level;}return 1;}
inline D2SeedStrc* ITEMS_GetItemSeed(Unit*u){if(auto data=ITEMS_GetItemData(u))return &data->seed;return nullptr;}
__forceinline unsigned SEED_RollRandomNumber(D2SeedStrc*p){unsigned long long n=0x6ac690c5ull*p->low+p->high;p->high=(unsigned)(n>>32);p->low=(unsigned)n;return (unsigned)n;}
__forceinline unsigned SEED_RollLimitedRandomNumber(D2SeedStrc*p,int max){if(max<=0)return 0;if((max-1)&max)return SEED_RollRandomNumber(p)%(unsigned)max;return SEED_RollRandomNumber(p)&(max-1);}
inline int SetIfValid(unsigned char version,StatList*list,int stat,int value,unsigned short layer){if(list)return STATLIST_SetStatValue(version,list,stat,value,layer);return 0;}
#define D2_MIN(a,b) ((a)<(b)?(a):(b))
#define D2_MAX(a,b) ((a)>(b)?(a):(b))
// 0x00000001402D2980
int ITEMMODS_PropertyFunc19(unsigned char version,int type,Unit*unit,Unit*item,const Property*property,int set,unsigned short stat,int layer,int value,int state,int flags,Unit*target){
 if(!property)return 0;if(!item)return 0;if(reinterpret_cast<ItemView*>(item)->type!=4)return 0;
 int skill=property->layer;if(skill<0||skill>=SkillsCount(version)||!GetSkillRecord(version,skill))return 0;
 int level=property->max;
 if(level==0){level=(ITEMS_GetItemLevel(item)-RequiredLevel(version,skill))/4+1;level=D2_MIN(D2_MAX(level,1),SkillMaxLevel(version,skill));}
 else if(level<0){int required=RequiredLevel(version,skill);int divisor=99-required;if(divisor<1)divisor=1;divisor=-(divisor/level);if(divisor<1)divisor=1;level=(ITEMS_GetItemLevel(item)-required)/divisor;if(level<=0)level=1;}
 int charges=property->min;if(charges==0)charges=5;else if(charges<0){charges=-charges;charges+=charges*level/8;}charges=D2_MIN(D2_MAX(charges,1),255);
 int current=SEED_RollLimitedRandomNumber(ITEMS_GetItemSeed(item),charges-charges/8)+charges/8+1;
 auto list=ITEMMODS_GetOrCreateStatList(unit,item,state,flags);
 SetIfValid(version,list,static_cast<short>(stat),(current&255)+(charges<<8),static_cast<unsigned short>((skill<<Tables(version)->skillShift)+(Tables(version)->skillMask&level)));
 return charges;
}
