#include "D2Assert.h"
struct D2UnitStrc{char pad[0x1BD];unsigned char version;};
struct Record_1401B7560{char a[0x24];unsigned flags;char b[0x30];int calc[3];char c[0x10];short stat;char d[0x2A];short state;};
struct Record_1400F94C0;struct StatRecord;struct StatList;struct Entry_140254A60;struct Unit_140254A60;struct Object_1402019A0;
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
Record_1400F94C0*sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int BaseStat(StatList*,int,StatRecord*); // 0x0000000140250EA0
Entry_140254A60*sub_0000000140254A60(Unit_140254A60*,int); // 0x0000000140254A60
int sub_00000001402C1610(unsigned char,Object_1402019A0*,int,int,int); // 0x00000001402C1610
struct Tables{char a[0x2D0];int states;char b[0xFC4];int stats;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
inline int Value(unsigned char v,Entry_140254A60*l,int stat){auto r=sub_00000001400F94C0(v,stat);if(!r)return 0;return BaseStat(reinterpret_cast<StatList*>(l),int(unsigned(stat)<<16),reinterpret_cast<StatRecord*>(r));}
#define MIN(a,b) ((a)<(b)?(a):(b))
#define MAX(a,b) ((a)>(b)?(a):(b))
// Complete primary Unknown_004F1430.cpp420; modern dataset and packed-stat ABI retained.
// iblis: differs same actual Unit prefix as canonical D2UnitStrc.
// 0x0000000140200F70
int sub_0000000140200F70(D2UnitStrc*u,int id,int level){auto v=Version(u);auto row=sub_000000014006CD90(v,id);if(!row)return 0;if(!(row->flags&4))return sub_00000001402C1610(v,reinterpret_cast<Object_1402019A0*>(u),row->calc[0],id,level);if(row->state>=0&&row->state<GetTables(v)->states){if(row->stat<0||row->stat>=GetTables(v)->stats)return sub_00000001402C1610(v,reinterpret_cast<Object_1402019A0*>(u),row->calc[0],id,level);auto list=sub_0000000140254A60(reinterpret_cast<Unit_140254A60*>(u),row->state);if(!list)return sub_00000001402C1610(v,reinterpret_cast<Object_1402019A0*>(u),row->calc[0],id,level);int index=Value(v,list,row->stat);index=MIN(MAX(index,1),3);return sub_00000001402C1610(v,reinterpret_cast<Object_1402019A0*>(u),row->calc[index-1],id,level);}return sub_00000001402C1610(v,reinterpret_cast<Object_1402019A0*>(u),row->calc[0],id,level);}
