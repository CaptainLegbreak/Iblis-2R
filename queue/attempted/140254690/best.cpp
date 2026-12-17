#include "D2Assert.h"
// Actual STATLIST_GetUnitStatBonus algorithm with LTCG-inlined full/base-stat accessors.
struct StatList;struct Record_1400F94C0{char aData[0x144];};
struct Unit{char pad[0x88];StatList* stats;char p[0x12d];unsigned char version;};
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int sub_0000000140250F10(StatList*,int,Record_1400F94C0*); // 0x0000000140250F10
int sub_0000000140250EA0(StatList*,int,Record_1400F94C0*); // 0x0000000140250EA0
inline int Full(unsigned char version,StatList* stats,int id,unsigned short layer){auto record=sub_00000001400F94C0(version,id);if(!record)return 0;return sub_0000000140250F10(stats,(id<<16)+layer,record);}
inline int Base(unsigned char version,StatList* stats,int id,unsigned short layer){auto record=sub_00000001400F94C0(version,id);if(!record)return 0;return sub_0000000140250EA0(stats,(id<<16)+layer,record);}
// 0x0000000140254690
int sub_0000000140254690(Unit* unit,int id,unsigned short layer){D2_ASSERT(unit);auto stats=unit->stats;auto version=unit->version;int result=0;if(stats){int full=Full(version,stats,id,layer);result=full-Base(version,stats,id,layer);}return result;}
