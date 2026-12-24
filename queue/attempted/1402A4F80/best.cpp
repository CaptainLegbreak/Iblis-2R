// Non-original volatile output initialization keeps its independent zero publication.
#include "D2Assert.h"
// Non-original minimal table prefix and eight-byte code buffer; source uses actual eleven-formal code formatter ABI.
struct Table{char p[0x14f8];char* codes;};struct D2DataTablesSlotStrc{Table* table;void* other;};extern D2DataTablesSlotStrc g_0000000141D259C0[4]; // 0x0000000141D259C0
void sub_000000014028E6A0(void*,int,int,int,void*,char*,unsigned long long,int*,int,int,unsigned char); // 0x000000014028E6A0
void* sub_00000001402A4E40(unsigned char,char*); // 0x00000001402A4E40
// 0x00000001402A4F80
void* sub_00000001402A4F80(void* context,int first,int second,int type,void* extra,unsigned char version){char code[8]={};volatile int value=0;sub_000000014028E6A0(context,first,second,type,extra,code,8,(int*)&value,0,1,version);auto result=sub_00000001402A4E40(version,code);if(!result){D2_ASSERT((unsigned char)(version-1)<=2);result=g_0000000141D259C0[version].table->codes+0x808;}return result;}


