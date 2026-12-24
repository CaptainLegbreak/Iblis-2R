#include "D2Assert.h"
// Actual unpaired93847 1403D3510 ITEMMODS_ApplyEthereal and positivelymatched property23 caller.
struct StatList;struct StatRecord;struct Record_1400DD5D0;
struct ItemData{char pad0[0x18];unsigned dwItemFlags;};
struct Unit{int type,classId;char p8[8];ItemData*data;char p18[0x88-0x18];StatList*stats;char p90[0x1BD-0x90];unsigned char version;};
Record_1400DD5D0* StatCost(unsigned char,int); // 0x00000001400DD5D0
int BaseStat(StatList*,int,StatRecord*); // 0x000000014020BB00
void SetStat(Unit*,int,int,unsigned short); // 0x000000014020E5D0
// iblis: differs actual submitted254410 definition establishes fourth unsignedshort layer; older int caller declarations are weak.
int IsA(void*,int); // 0x000000014022CD00
// Actual null-safe accessor body previouslysource-proven in work140283E90.
inline int GetUnitBaseStat(Unit*u,int stat,unsigned short layer){if(!u)return 0;auto record=StatCost(u->version,stat);if(!record)return 0;if(!u->stats)return 0;return BaseStat(u->stats,(stat<<16)+layer,reinterpret_cast<StatRecord*>(record));}
// Retail nullable item-flag view retains actual type/data guards; only actualmain assertion is emitted.
inline void SetItemFlag(Unit*u,unsigned flag,bool set){if(u&&u->type==4){if(auto data=u->data){if(set)data->dwItemFlags|=flag;else data->dwItemFlags&=~flag;}}}
inline void Scale(Unit*u,int stat,unsigned short layer){SetStat(u,stat,GetUnitBaseStat(u,stat,layer)*3/2,layer);}
// 0x0000000140286B60
void ITEMMODS_ApplyEthereal(Unit*item){D2_ASSERT(item);SetItemFlag(item,0x400000,true);if(IsA(item,45)){Scale(item,21,0);Scale(item,22,0);Scale(item,23,0);Scale(item,24,0);Scale(item,159,0);Scale(item,160,0);}else Scale(item,31,0);}
