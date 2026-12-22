#include "D2Assert.h"
struct StatList;struct StatRecord;struct Record_1400F94C0;struct Record_140078690{char pad[0x38];unsigned base;};
struct Unit{int type,kind;char pad[0x80];StatList* stats;char pad2[0x12d];unsigned char version;};
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
Record_140078690* sub_0000000140078690(unsigned char,int); // 0x140078690
int sub_0000000140250F10(StatList*,int,StatRecord*); // 0x140250F10
inline int Stat(Unit* unit,int id,int layer){if(!unit)return 0;auto stats=unit->stats;if(!stats)return 0;auto record=sub_00000001400F94C0(unit->version,id);if(!record)return 0;return sub_0000000140250F10(stats,(id<<16)|(layer&0xffff),reinterpret_cast<StatRecord*>(record));}
inline unsigned Base(Unit* unit){if(!unit||unit->type!=0)return 0;auto record=sub_0000000140078690(unit->version,unit->kind);if(record)return record->base;return 0;}
// Adapted from actual D2MOO UNITS_GetAttackRate00622680: hit+5*(dexterity-7)+unsigned class ToHitFactor.
// 0x140281FE0
int sub_0000000140281FE0(Unit* unit){D2_ASSERT(unit&&unit->type==0);int hit=Stat(unit,19,0);int dexterity=Stat(unit,2,0);int attack=hit+5*(dexterity-7);return attack+Base(unit);}
