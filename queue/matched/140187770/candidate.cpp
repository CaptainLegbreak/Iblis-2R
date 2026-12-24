#include "D2Assert.h"
struct StatList;struct StatRecord;struct Record_1400DD5D0 {char data[0x144];};
struct D2UnitStrc;
struct Unit {int type;unsigned classId;char pad08[0x80];StatList* stats;char pad90[0x12d];unsigned char version;};
struct Record_140214DE0 {char pad00[0x142];bool bFlag142;char tail[0x1c0-0x143];};
Record_140214DE0* sub_0000000140214DE0(unsigned char,unsigned); // 0x0000000140214DE0
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int GetTotal(StatList*,int,StatRecord*); // 0x000000014020BB70
int sub_0000000140228C10(D2UnitStrc*); // 0x0000000140228C10
inline Record_140214DE0* BaseRecord(Unit* item){auto record=sub_0000000140214DE0(item->version,item->classId);D2_ASSERT(record);return record;}
inline int StatTotal(Unit* item,StatList* stats,int stat){if(!item)return 0;if(!stats)return 0;auto record=sub_00000001400DD5D0(item->version,stat);if(!record)return 0;return GetTotal(stats,stat<<16,reinterpret_cast<StatRecord*>(record));}
// The total of stat 70 on an item whose base record has the flag at +0x142 set, when 0x140228C10 accepts the item;
// 0 otherwise.
// 0x0000000140187770
int sub_0000000140187770(void* pUnused,Unit* item){if(!sub_0000000140228C10(reinterpret_cast<D2UnitStrc*>(item))||!item||item->type!=4)return 0;auto record=BaseRecord(item);if(!record->bFlag142)return 0;return StatTotal(item,item->stats,70);}
