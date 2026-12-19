#include "D2Assert.h"
struct StatList;struct StatRecord;struct Record_1400F94C0 {char data[0x144];};
struct Unit {int type;unsigned classId;char pad08[0x80];StatList* stats;char pad90[0x12d];unsigned char version;};
struct Record_14025BCE0 {char pad00[0xf0];int maxStack;char tail[0x1c0-0xf4];};
Record_14025BCE0* sub_000000014025BCE0(unsigned char,unsigned); // 0x000000014025BCE0
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int sub_0000000140250F10(StatList*,int,StatRecord*); // 0x0000000140250F10
inline Record_14025BCE0* BaseRecord(Unit* item){auto record=sub_000000014025BCE0(item->version,item->classId);D2_ASSERT(record);return record;}
inline int AddedStack(Unit* item,StatList* stats){if(!item)return 0;if(!stats)return 0;auto record=sub_00000001400F94C0(item->version,254);if(!record)return 0;return sub_0000000140250F10(stats,0xfe0000,reinterpret_cast<StatRecord*>(record));}
// ITEMS_GetTotalMaxStack, Codex006295B0, with version-aware record getter.
// 0x00000001402726B0
int sub_00000001402726B0(Unit* item){D2_ASSERT(item);D2_ASSERT(item->type==4);auto record=BaseRecord(item);auto stats=item->stats;int result=record->maxStack;result+=AddedStack(item,stats);return result<511?result:511;}
