#include "D2Assert.h"
struct Record_140078690{unsigned char aData[0xD4];};
Record_140078690* sub_0000000140078690(unsigned char,int); // 0x0000000140078690
void sub_00000001407D0360(const char*); // 0x00000001407D0360
struct Unit254770{char p0[4];int classId;char p8[0x1B5];unsigned char version;};
// Non-original class-record/unit byte views; dispatch cases follow original embedded13-entry jump table.
// 0x0000000140254770
int sub_0000000140254770(Unit254770* unit,int type){Record_140078690* record;if(!unit)record=sub_0000000140078690(0,-1);else record=sub_0000000140078690(unit->version,unit->classId);D2_ASSERT(record);switch(type){case 0:return record->aData[0x30];case 1:return record->aData[0x32];case 2:return record->aData[0x31];case 3:return record->aData[0x33];case 6:case 7:return(record->aData[0x35]+record->aData[0x33])<<8;case 8:case 9:return record->aData[0x32]<<8;case 10:case 11:return record->aData[0x34]<<8;case 12:return 1;default:sub_00000001407D0360("Invalid Base Stat Type requested");return 0;}}
