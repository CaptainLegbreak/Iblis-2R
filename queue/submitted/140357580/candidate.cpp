#include "D2Assert.h"
struct StatRecord;struct Record_1400DD5D0{char data[0x144];};
struct StatList{char p0[0x1C];int state;char p20[0xAE4];unsigned flag;};
struct Unit{int type;char p4[0x84];StatList* stats;char p90[0x12D];unsigned char version;};
struct D2DataTablesStrc{char p0[0x298];int states;};struct D2DataTablesSlotStrc{D2DataTablesStrc* pDataTables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int sub_000000014020BB70(StatList*,int,StatRecord*); // 0x000000014020BB70
struct Unit_140236970;
void* sub_0000000140236970(Unit_140236970*); // 0x0000000140236970
struct Inventory3A3060{unsigned signature;char p4[0xC];void* first;};
inline int HasState(Unit* unit){if(!unit)return false;switch(unit->type){case 0:case 1:case 3:break;default:return false;}auto version=unit->version;D2_ASSERT(version>=1&&version<=3);if(g_aDataTables[version].pDataTables->states<=186)return false;auto list=unit->stats;if(!list||list->state>=0)return false;if(list->flag&0x4000000)return true;return false;}
__forceinline int Stat(Unit* unit){auto list=unit->stats;if(!list)return 0;auto record=sub_00000001400DD5D0(unit->version,15);if(!record)return 0;return sub_000000014020BB70(list,15<<16,(StatRecord*)record);}
// Non-original live state-bit/table/unit prefixes; state186 occupies observed stats+B44 bit26. Inventory view adapts canonical opaque getter.
// 0x0000000140357580
bool sub_0000000140357580(Unit* unit){D2_ASSERT(HasState(unit));if(Stat(unit))return false;auto inventory=(Inventory3A3060*)sub_0000000140236970((Unit_140236970*)unit);if(inventory&&inventory->signature==0x1020304&&inventory->first)return false;return true;}

