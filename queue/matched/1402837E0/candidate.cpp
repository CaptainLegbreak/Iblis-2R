#include "D2Assert.h"
struct Unit {int type;int classId;char pad08[4];int mode;char pad10[0x30];void* sequence;char pad48[0x10];int sequenceMode;char pad5C[0x161];unsigned char version;};
struct Record_14006CAE0 {char pad00[0x32];short baseId;char tail[0x1fc-0x34];};
Record_14006CAE0* sub_000000014006CAE0(unsigned char,int); // 0x000000014006CAE0
struct Tables {char pad00[0xf98];int monsterCount;};
struct D2DataTablesSlotStrc {Tables* tables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
// The unit's mode, null-safe (an inlined getter: its unsigned switch puts the mode in eax, as retail has it).
inline int AnimModeNoSeq(Unit* u){if(!u)return 0;return u->mode;}
inline int AnimMode(Unit* u){if(u->sequence)return u->sequenceMode;return u->mode;}
inline int BaseId(Unit* u,unsigned char version){int id=u->classId;auto record=sub_000000014006CAE0(version,id);if(record)id=record->baseId;return id;}
// Retail's validated result is narrowed to16bits before comparison (CMP BX,110), after full-width bounds checks.
inline short ValidateId(unsigned char version,int id){if(id<0)return -1;D2_ASSERT(version>=1&&version<=3);if(id>=g_aDataTables[version].tables->monsterCount)return -1;return id;}
// UNITS_IsInMovingMode, Codex00622D00.
// 0x00000001402837E0
int sub_00000001402837E0(Unit* unit){if(!unit)return 0;int type=unit->type;unsigned char version=unit->version;switch(type){case 0:switch((unsigned)AnimMode(unit)){case 2:case 3:case 6:return 1;default:return 0;}case 1:switch((unsigned)AnimModeNoSeq(unit)){case 2:case 15:return 1;case 8:case 9:if(ValidateId(version,BaseId(unit,version))==110)return 1;return 0;default:return 0;}case 3:D2_ASSERT(unit->type!=3);return 0;default:return 0;}}
