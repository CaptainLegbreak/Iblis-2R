#include "D2Assert.h"
struct StatList;struct StatRecord;struct Record_1400F94C0 {char data[0x144];};
struct D2UnitStrc;
struct Unit {int type;unsigned classId;char pad08[0x80];StatList* stats;char pad90[0x12d];unsigned char version;};
struct Record_14025BCE0 {char pad00[0x142];bool bFlag142;char tail[0x1c0-0x143];};
Record_14025BCE0* sub_000000014025BCE0(unsigned char,unsigned); // 0x000000014025BCE0
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int GetTotal(StatList*,int,StatRecord*); // 0x0000000140250F10
int sub_000000014026FA00(D2UnitStrc*); // 0x000000014026FA00
inline Record_14025BCE0* BaseRecord(Unit* item){auto record=sub_000000014025BCE0(item->version,item->classId);D2_ASSERT(record);return record;}
inline int StatTotal(Unit* item,StatList* stats,int stat){if(!item)return 0;if(!stats)return 0;auto record=sub_00000001400F94C0(item->version,stat);if(!record)return 0;return GetTotal(stats,stat<<16,reinterpret_cast<StatRecord*>(record));}
// The total of stat 70 on an item whose base record has the flag at +0x142 set, when 0x14026FA00 accepts the item;
// 0 otherwise.
// 0x00000001401C9B80
int sub_00000001401C9B80(void* pUnused,Unit* item){if(!sub_000000014026FA00(reinterpret_cast<D2UnitStrc*>(item))||!item||item->type!=4)return 0;auto record=BaseRecord(item);if(!record->bFlag142)return 0;return StatTotal(item,item->stats,70);}
