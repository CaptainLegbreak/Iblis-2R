#include "D2Assert.h"
// Complete actual Codex ItemTbls.cpp689 DATATBLS_ItemParamLinker, independently anchored by supportedRunes t1param callback.
// Modern callback keeps dataset,text,record,offset; unused legacy position/row/column are absent from this current parser API.
struct Tables{char p0[0x2A8];void*states;char p1[0x11C8 - 0x2B0];void*skills;char p2[0x1400 - 0x11D0];void*monTypes;};
struct D2DataTablesSlotStrc{Tables*tables;void*other;};extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
// iblis: differs same actual16B dataset slots with partial linker fields corroborated by whole source-known parser.
int sub_00000001407622C0(void*,const char*); // 0x00000001407622C0
// iblis: differs existingshort return view only consumes low16 in matched25BE40; this actualsource int GetLinkIndex and current EAX sign-tests preserve the full index. Same two current inputs, no callee body/clobber claim.
int atoi(const char*); // 0x00000001414E7C80
// Actual primary atoi role, opaque runtime implementation; not a matching target here.
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
// 0x0000000140214E40
void sub_0000000140214E40(unsigned char version,const char*text,void*record,int offset){
 int row=0;
 if(record){auto tables=GetTables(version);int*value=(int*)((char*)record+offset);
  if(text&&*text){
   if(*text=='-'||(*text>='0'&&*text<='9')){*value=atoi(text);return;}
   if(tables->skills){row=sub_00000001407622C0(tables->skills,text);if(row>=0){*value=row;return;}}
   if(tables->monTypes){row=sub_00000001407622C0(tables->monTypes,text);if(row>=0){*value=row;return;}}
   if(!tables->states||(row=sub_00000001407622C0(tables->states,text))<0){*value=0;return;}
   *value=row;return;
  }
  *value=0;
 }
}
