#include "D2Assert.h"
struct StatList {char padding[0x1C];int flags;char gap20[0x48];StatList* previous;char gap70[0x20];StatList* last;char gapD8[0xAF0 - 0x98];unsigned int StatFlags[2];};
struct Unit {int type;char padding[0x84];StatList* stats;char gap90[0x1BD - 0x90];unsigned char tableIndex;};
Unit* sub_000000014006B290(int); // 0x000000014006B290
extern int g_PlayerIndex; // 0x0000000141DD2314
struct D2DataTablesStrc {char padding[0x298];int nStatesTxtRecordCount;};
struct D2DataTablesSlotStrc {D2DataTablesStrc* pDataTables;void* pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
// Tests basic linked-stat flags first, then the local player's state54.
// 0x00000001400AE610
int sub_00000001400AE610(Unit* p) {
 D2_ASSERT(p);
 // STATLIST_GetStatListFromUnitAndFlag(...,2), D2MOO D2StatList.cpp00625760 constant-flag body inlined.
 if(p->stats && p->stats->flags<0)for(StatList* list=p->stats->last;list;list=list->previous)if(list->flags&2)return 1;
 Unit* local=sub_000000014006B290(g_PlayerIndex);
 // non-original: explicit constant-state54 inlining of the D2MOO STATES_CheckState predicate and D2R version accessor.
 if(!local)return 0;switch(local->type){case 0:case 1:case 3:break;default:return 0;}
 unsigned char version=local->tableIndex;D2_ASSERT(version>=1 && version<=3);
 if(g_aDataTables[version].pDataTables->nStatesTxtRecordCount>54 && local->stats && local->stats->flags<0 && (local->stats->StatFlags[1]&0x400000))return 1;
 return 0;
}
