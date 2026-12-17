#include "D2Assert.h"
struct Ai{char pad[0x80];int index;};
struct Monster{char pad[0x38];Ai* ai;};
struct Unit{int type;char pad[12];Monster* data;char pad2[0x1a5];unsigned char version;};
struct D2DataTablesStrc{char pad[0xf98];int count;};
struct D2DataTablesSlotStrc{D2DataTablesStrc* tables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x141E14C40
// Guarded direct-callee inspection proves32-bit selector/skill inputs and three DWORD output pointers.
// non-original: the unused fourth ABI slot is an opaque pointer placeholder; its original source type is unresolved.
int sub_0000000140297F40(Unit*,int,int,void*,int*,int*,int*); // 0x140297F40
__forceinline D2DataTablesStrc* GetTables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables;}
inline Ai* GetAi(Unit* unit){if(unit&&unit->type==1){auto data=unit->data;if(data)return data->ai;}return nullptr;}
// 0x1403B6880
int sub_00000001403B6880(Unit* unit,int a,int b,void* c,int* d,int* e,int* f){unsigned char version;if(!unit)version=0;else version=unit->version;int selected=sub_0000000140297F40(unit,a,b,c,d,e,f);if(!(selected>=0&&selected<GetTables(version)->count)){selected=GetAi(unit)->index;if(selected<=0||selected>=GetTables(version)->count)return -1;}return selected;}
