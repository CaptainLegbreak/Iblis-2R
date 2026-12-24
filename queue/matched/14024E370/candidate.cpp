// Source by chat 2r-lanes0709-esk (esk), released as a near miss; it matches since match.py learned more of what link-time code generation does.
#include "D2Assert.h"
// Non-original minimal perversion signed-state list and stat-list prefixes; protected252850 onlydeclared.
struct Unit{char p[0x128];unsigned flagsEx;char p12c[0x91];unsigned char version;};struct Entry_14020EC20{char p[0x1c];int flags;};struct Tables{char p[0x468];short* ids;unsigned long long count;};struct D2DataTablesSlotStrc{Tables* pDataTables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
unsigned sub_0000000140255660(Unit*,int); // 0x0000000140255660
// iblis: differs actual submitted29D380 definition returnsuint, same D2Unit prefix.
Entry_14020EC20* sub_000000014020EC20(Unit*,int); // 0x000000014020EC20
// iblis: differs sameUnit prefix as canonical Unit_14020EC20.
void sub_000000014020D2B0(unsigned char,void*); // 0x000000014020D2B0
void STATLIST_FreeStatList(unsigned char,Entry_14020EC20*); // 0x000000014020D610
// iblis: differs same real stat-list object as canonical sub_000000014020D770_Data.
struct D2UnitStrc;
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x00000001402554A0
// 0x000000014024E370
int sub_000000014024E370(Unit* unit){if(!unit||!(unit->flagsEx&8))return 0;auto version=unit->version;D2_ASSERT(version>=1&&version<=3);auto tables=g_aDataTables[version].pDataTables;auto end=tables->ids+tables->count;for(auto current=tables->ids;current!=end;++current){int id=*current;if(sub_0000000140255660(unit,id)){auto stats=sub_000000014020EC20(unit,id);if(stats){sub_000000014020D2B0(unit->version,stats);if(stats->flags>=0)STATLIST_FreeStatList(version,stats);}sub_00000001402554A0((D2UnitStrc*)unit, id, 0);}}return 1;}
