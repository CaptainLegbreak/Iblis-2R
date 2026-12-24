#include "D2Assert.h"
struct Unit {int type;unsigned classId;char pad08[0x1b5];unsigned char version;};
struct Record_140214DE0 {char pad00[0x14c];unsigned char hitClass;char tail[0x1c0-0x14d];};
struct Linked_140067150 {char pad00[0x14];unsigned char hitClass;char tail[0x128-0x15];};
void* Weapon(void*); // 0x000000014023B720
Record_140214DE0* sub_0000000140214DE0(unsigned char,unsigned); // 0x0000000140214DE0
Linked_140067150* sub_0000000140067150(unsigned char,int); // 0x0000000140067150
inline unsigned char ItemHitClass(Unit* item){D2_ASSERT(item->type==4);auto record=sub_0000000140214DE0(item->version,item->classId);D2_ASSERT(record);return record->hitClass;}
// UNITS_GetHitClass, Codex00623C20; retail weapon getter specialized for skill0.
// 0x000000014023CB60
int sub_000000014023CB60(Unit* unit){if(unit){if(unit->type==0){auto item=static_cast<Unit*>(Weapon(unit));if(item)return ItemHitClass(item);else return 1;}else if(unit->type==1){auto record=sub_0000000140067150(unit->version,unit->classId);if(record)return record->hitClass;}}return 0;}
