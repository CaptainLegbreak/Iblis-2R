// iblis: std:c++17
#include "D2Assert.h"
// Complete primary PlrSkills403; validated ClientStateSet ordinal1. Modern state flag is bit5.
struct Unit {char prefix[0x1BD];unsigned char version;};
struct Record_1401B75D0;
Record_1401B75D0* sub_00000001401B75D0(unsigned char,int); // 0x1401B75D0
struct StateRow {char prefix[0xE];short overlay;unsigned flags;char gap14[4];short stat;};
struct D2DataTablesStrc {char prefix[0x1268];int overlays;char gap126C[0x1298-0x126C];int stats;};
struct D2DataTablesSlotStrc {D2DataTablesStrc*pDataTables;void*pUnused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x141E14C40
__forceinline D2DataTablesStrc*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].pDataTables;}
inline unsigned char Version(Unit*u){unsigned char v=0;if(u)v=u->version;return v;}
struct TagD_ { explicit TagD_() = default; };
inline constexpr TagD_ g_tTagD{};
void sub_00000001400E28D0(Unit*, TagD_,int); // 0x1400E28D0
int sub_0000000140254590(Unit*,int,unsigned short); // 0x140254590
void sub_00000001400E2380(Unit*,int,int,int,int,int,int); // 0x1400E2380
// iblis: differs Current seven-input API independently established by full ordinary callee audit in exact1FFA40; classic eighth speed-jitter branch removed. Remains opaque.
// 0x1401CBD10
void sub_00000001401CBD10(Unit*u,int state){
 auto version=Version(u);auto row=reinterpret_cast<StateRow*>(sub_00000001401B75D0(version,state));
 if(!row||!(row->flags&0x20))return;
 if(row->overlay<=0||row->overlay>=GetTables(version)->overlays||row->stat<0||row->stat>GetTables(version)->stats)return;
 for(int i=0;i<3;++i)sub_00000001400E28D0(u, g_tTagD,row->overlay+i);
 int level=sub_0000000140254590(u,row->stat,0);
 if(level>=1&&level<=3)sub_00000001400E2380(u,row->overlay+level-1,3,0,0,0,0);
}
