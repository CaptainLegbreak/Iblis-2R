// Source by chat 2r-lanes0709-esk (esk), released as a near miss; it matches since match.py learned more of what link-time code generation does.
#include "D2Assert.h"
// Non-original minimal perversion signed-state list and stat-list prefixes; protected252850 onlydeclared.
struct Unit{char p[0x128];unsigned flagsEx;char p12c[0x91];unsigned char version;};struct Entry_140254A60{char p[0x1c];int flags;};struct Tables{char p[0x4a0];short* ids;unsigned long long count;};struct D2DataTablesSlotStrc{Tables* pDataTables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
unsigned sub_000000014029D380(Unit*,int); // 0x000000014029D380
// iblis: differs actual submitted29D380 definition returnsuint, same D2Unit prefix.
Entry_140254A60* sub_0000000140254A60(Unit*,int); // 0x0000000140254A60
// iblis: differs sameUnit prefix as canonical Unit_140254A60.
void sub_0000000140252850(unsigned char,void*); // 0x0000000140252850
void STATLIST_FreeStatList(unsigned char,Entry_140254A60*); // 0x0000000140253270
// iblis: differs same real stat-list object as canonical sub_00000001402533C0_Data.
struct D2UnitStrc;
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x000000014029D1C0
// 0x0000000140295330
int sub_0000000140295330(Unit* unit){if(!unit||!(unit->flagsEx&8))return 0;auto version=unit->version;D2_ASSERT(version>=1&&version<=3);auto tables=g_aDataTables[version].pDataTables;auto end=tables->ids+tables->count;for(auto current=tables->ids;current!=end;++current){int id=*current;if(sub_000000014029D380(unit,id)){auto stats=sub_0000000140254A60(unit,id);if(stats){sub_0000000140252850(unit->version,stats);if(stats->flags>=0)STATLIST_FreeStatList(version,stats);}sub_000000014029D1C0((D2UnitStrc*)unit, id, 0);}}return 1;}
