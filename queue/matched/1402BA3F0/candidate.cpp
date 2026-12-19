#include "D2Assert.h"
struct Preset{unsigned char act,type;unsigned short place;};
struct Tables{char before[0xFA8];void*monStats;char toPlace[0x1008-0xFB0];void*monPlace;char toSuper[0x10C8-0x1010];void*superUnique;};
struct D2DataTablesSlotStrc{Tables*tables;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
int sub_00000001407D3200(void*,const char*); // 0x00000001407D3200
// iblis: differs complete primary FOG_GetLinkIndex returns int and this current caller tests full EAX without a short extension/truncation. Preserve source-proved full32 result, not unrelated short inference; no callee body/clobber claim.
inline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
// Full primary MonsterTbls.cpp3061, independently corroborated MonPreset Place callback.
// 0x00000001402BA3F0
void sub_00000001402BA3F0(unsigned char version,const char*text,Preset*record){
 int row=0;
 if(record){
 record->type=0;record->place=0;
 if(text&&*text){auto tables=GetTables(version);
 row=sub_00000001407D3200(tables->superUnique,text);if(row>=0){record->type=2;record->place=(unsigned short)row;return;}
 row=sub_00000001407D3200(tables->monStats,text);if(row>=0){record->type=1;record->place=(unsigned short)row;return;}
 row=sub_00000001407D3200(tables->monPlace,text);if(row>=0){record->type=0;record->place=(unsigned short)row;}
 }
 }
}
