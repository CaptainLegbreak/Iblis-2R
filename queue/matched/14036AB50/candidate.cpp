#include "D2Assert.h"
struct Ai{char pad[0x80];int index;};
struct Monster{char pad[0x30];Ai* ai;};
struct Unit{int type;char pad[12];Monster* data;char pad2[0x1a5];unsigned char version;};
struct D2DataTablesStrc{char pad[0xF60];int count;};
struct D2DataTablesSlotStrc{D2DataTablesStrc* tables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x141D259C0
// Guarded direct-callee inspection proves32-bit selector/skill inputs and three DWORD output pointers.
// non-original: the unused fourth ABI slot is an opaque pointer placeholder; its original source type is unresolved.
int sub_00000001402502E0(Unit*,int,int,void*,int*,int*,int*); // 0x1402502E0
__forceinline D2DataTablesStrc* GetTables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables;}
inline Ai* GetAi(Unit* unit){if(unit&&unit->type==1){auto data=unit->data;if(data)return data->ai;}return nullptr;}
// 0x14036AB50
int sub_000000014036AB50(Unit* unit,int a,int b,void* c,int* d,int* e,int* f){unsigned char version;if(!unit)version=0;else version=unit->version;int selected=sub_00000001402502E0(unit,a,b,c,d,e,f);if(!(selected>=0&&selected<GetTables(version)->count)){selected=GetAi(unit)->index;if(selected<=0||selected>=GetTables(version)->count)return -1;}return selected;}
