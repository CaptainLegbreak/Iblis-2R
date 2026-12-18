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
inline int RequiredLevel(unsigned char version,int skill){auto record=GetSkillRecord(version,skill);if(!record)return 0x7fffffff;return record->nRequiredLevel;}
inline ItemData* ITEMS_GetItemData(Unit*unit){auto u=reinterpret_cast<ItemView*>(unit);if(u&&u->type==4)return u->data;return nullptr;}
inline int ITEMS_GetItemLevel(Unit*u){if(auto data=ITEMS_GetItemData(u)){if(data->level<1)data->level=1;return data->level;}return 1;}
inline D2SeedStrc* ITEMS_GetItemSeed(Unit*u){auto item=reinterpret_cast<ItemView*>(u);if(item&&item->type==4){if(auto data=item->data)return &data->seed;}return nullptr;}
int sub_00000001402D2620(unsigned char,int,int,int); // 0x00000001402D2620
int sub_00000001402D1180(unsigned char,void*,Unit*,Unit*,const Property*,int,unsigned short,unsigned short,int,int,int); // 0x00000001402D1180
// iblis: differs actual eleven-slot AddProperty typed unit/property ABI, canonical ignored reserved second slot retained.
// Actual primary Codex PropertyFunc11/65F470 source. Current retail extracts its actual modifier/itemlevel/skill calculation into known ordinary2D2620 (prior full source packet), not the whole source inlined here. Non-original identical-arm legacy trick omitted.
// 0x00000001402D2710
int sub_00000001402D2710(unsigned char version,int type,Unit* unit,Unit* item,const Property*property,int set,unsigned short stat,int layer,int value,int state,int flags,Unit* target){if(!property)return 0;const int skill=property->layer;if(skill<0||skill>=SkillsCount(version))return 0;int chance=property->min;if(chance<=0)chance=5;value=sub_00000001402D2620(version,property->max,ITEMS_GetItemLevel(item),skill);return sub_00000001402D1180(version,nullptr,unit,item,property,set,stat,(skill<<6)+(value&63),chance,state,flags);}
