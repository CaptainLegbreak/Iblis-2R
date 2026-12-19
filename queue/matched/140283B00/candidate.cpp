#include "D2Assert.h"
struct Unit {int type;unsigned classId;char pad08[0x1b5];unsigned char version;};
struct Record_14025BCE0 {char pad00[0x14c];unsigned char hitClass;char tail[0x1c0-0x14d];};
struct Linked_14006CB50 {char pad00[0x14];unsigned char hitClass;char tail[0x128-0x15];};
void* sub_00000001402826C0(void*); // 0x00000001402826C0
Record_14025BCE0* sub_000000014025BCE0(unsigned char,unsigned); // 0x000000014025BCE0
Linked_14006CB50* sub_000000014006CB50(unsigned char,int); // 0x000000014006CB50
inline unsigned char ItemHitClass(Unit* item){D2_ASSERT(item->type==4);auto record=sub_000000014025BCE0(item->version,item->classId);D2_ASSERT(record);return record->hitClass;}
// UNITS_GetHitClass, Codex00623C20; retail weapon getter specialized for skill0.
// 0x0000000140283B00
int sub_0000000140283B00(Unit* unit){if(unit){if(unit->type==0){auto item=static_cast<Unit*>(sub_00000001402826C0(unit));if(item)return ItemHitClass(item);else return 1;}else if(unit->type==1){auto record=sub_000000014006CB50(unit->version,unit->classId);if(record)return record->hitClass;}}return 0;}
