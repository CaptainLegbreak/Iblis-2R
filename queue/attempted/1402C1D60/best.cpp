#include "D2Assert.h"
extern const unsigned char g_000000014172C738[]; // 0x000000014172C738
struct Context {const void* vtable;void* owner0;void* owner1;void* owner2;void* stats;void* owner3;void* owner4;void* owner5;int index;bool enabled;void* stats2;Context(void* owner,void* s):vtable(g_000000014172C738),owner0(owner),owner1(owner),owner2(owner),stats(s),owner3(owner),owner4(owner),owner5(owner),index(0),enabled(true),stats2(s){} };
// non-original: explicit callback-context ABI fields, carrying the retail dispatch table and repeated owner/stat aliases.
extern const unsigned char g_000000014172C738[]; // 0x000000014172C738
extern const unsigned char g_000000014163D690[]; // 0x000000014163D690
int sub_0000000140087430(int,int,void*); // 0x0000000140087430
int sub_00000001407D3640(unsigned char,const unsigned char*,int,int(*)(int,int,void*),const void*,int,Context*); // 0x00000001407D3640
struct DataTables {char pad00[0x260];const unsigned char* code;unsigned long long count;};
struct D2DataTablesSlotStrc {DataTables* tables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
// 0x00000001402C1D60
int sub_00000001402C1D60(unsigned char version,void* owner,void* stats,unsigned offset){D2_ASSERT(version>=1&&version<=3);auto tables=g_aDataTables[version].tables;if(offset>=tables->count)return 0;Context context(owner,stats);return sub_00000001407D3640(version,tables->code+offset,int(tables->count)-offset,sub_0000000140087430,g_000000014163D690,9,&context);}
