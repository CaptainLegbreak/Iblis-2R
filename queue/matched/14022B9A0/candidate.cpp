#include "D2Assert.h"
struct StatList;struct StatRecord;struct Record_1400DD5D0 {char data[0x144];};
struct Unit {int type;unsigned classId;char pad08[0x80];StatList* stats;char pad90[0x12d];unsigned char version;};
struct Record_140214DE0 {char pad00[0xf0];int maxStack;char tail[0x1c0-0xf4];};
Record_140214DE0* sub_0000000140214DE0(unsigned char,unsigned); // 0x0000000140214DE0
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int GetTotal(StatList*,int,StatRecord*); // 0x000000014020BB70
inline Record_140214DE0* BaseRecord(Unit* item){auto record=sub_0000000140214DE0(item->version,item->classId);D2_ASSERT(record);return record;}
inline int AddedStack(Unit* item,StatList* stats){if(!item)return 0;if(!stats)return 0;auto record=sub_00000001400DD5D0(item->version,254);if(!record)return 0;return GetTotal(stats,0xfe0000,reinterpret_cast<StatRecord*>(record));}
// ITEMS_GetTotalMaxStack, Codex006295B0, with version-aware record getter.
// 0x000000014022B9A0
int sub_000000014022B9A0(Unit* item){D2_ASSERT(item);D2_ASSERT(item->type==4);auto record=BaseRecord(item);auto stats=item->stats;int result=record->maxStack;result+=AddedStack(item,stats);return result<511?result:511;}
