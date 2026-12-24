// iblis: std:c++17
#include "D2Assert.h"
// Complete ItemTbls848 two-stage rare affix load; modern32B schemas/40B callback from supported2FB1D0.
using Size=unsigned long long;
extern "C" Size strlen(const char*);
extern "C" void* memcpy(void*,const void*,Size);
struct IAllocator_415AEB00;
struct AllocatorVTable {void* slots[4];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00 {AllocatorVTable* vtable;};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Record {unsigned unknown[3];unsigned short wStringId,wVersion,wIType[7],wEType[4];char szName[32];unsigned short pad46;};
struct ArrayStorage{Record*data;Size size;Size capacity:63;Size notOwned:1;__forceinline ArrayStorage(){data=nullptr;size=0;capacity=0;notOwned=0;}};
// Non-original separate destruction views over the identical actual24B vector
// prefix. Internal parse storage snapshots before GetAllocator; returned value
// destroys after obtaining it, as independently exact LoadSomeTxts23DC40.
struct Array:ArrayStorage{
 Array(ArrayStorage&&); // 0x0000000140221E90
 // iblis: differs source-storage base view, same real two-pointer move-constructor ABI and24B prefix; complete ordinary ctor audited, no body/clobber claim.
 __forceinline Array(Array&&other):Array(static_cast<ArrayStorage&&>(other)){}
 __forceinline ~Array(){if(!notOwned){auto a=sub_0000000140B3AC60();a->vtable->Free(a,data);}}
};
__forceinline void FreeInput(ArrayStorage&rows){if(!rows.notOwned){void*memory=rows.data;auto a=sub_0000000140B3AC60();a->vtable->Free(a,memory);rows.data=nullptr;}}

void sub_000000014021F2D0(Array*,Size); // 0x000000014021F2D0
// Actual direct value-return shape: local input owns its snapshot-first cleanup.
struct ArrayInput:ArrayStorage{__forceinline ~ArrayInput(){FreeInput(*this);}};
struct Callback {
 struct Functor {void*vtable;void*rows;Functor(){}};
 union {Functor object;void*storage[5];};
 // Actual active16B functor within40B callable, proven by supported93847 and exact loaders.
 __forceinline Callback(void*v,void*r):object(){object.rows=r;object.vtable=v;}
};
extern void* g_000000014163C090[]; // 0x000000014163C090
struct Field {const char* name;int type,length;Size offset;void* link;};
void sub_0000000140203F60(unsigned char,const char*,const char*,const char*,Field*,Size,Callback*); // 0x0000000140203F60
// iblis: differs typed current32B schema/40B callback, seven-slot physical API unchanged.
struct DataTables {
 char gap[0x1360];void* itemTypes;
 char gap2[0x1638-0x1368];Array rare;Record* suffix;Record* prefix;
};
struct D2DataTablesSlotStrc{DataTables*table;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
// iblis: differs typed current rare-vector and item-type linker views; identical16B slots.
__forceinline DataTables* GetTables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].table;}
__forceinline Array LoadRows(unsigned char version,const char*name,Field*fields){
 ArrayInput rows;
 {Callback callback(g_000000014163C090,&rows);
  sub_0000000140203F60(version,name,name,name,fields,72,&callback);
 }
 return Array(static_cast<ArrayStorage&&>(rows));
}
// Actual supported StringView construction boundary, independently exact23D9F0.
inline Size StringLength(const char*s){Size n;if(*s)n=strlen(s);else n=0;return n;}
struct sub_0000000140477D10_Key
{
    sub_0000000140477D10_Key(const char*s){pFirst=(void*)s;pSecond=(void*)StringLength(s);}
    void* pFirst;    // 0x00
    void* pSecond;   // 0x08
};

struct sub_0000000140477D10_Entry
{
    char aUnk00[0x18];
    unsigned short nValue;   // 0x18
};

struct sub_0000000140477D10_Result
{
    sub_0000000140477D10_Entry* pEntry;   // 0x00
    void* pNode;                          // 0x08
    void* aUnk10[2];                      // 0x10
};

struct sub_0000000140477D10_Table
{
    char aUnk00[0x20];
    sub_0000000140477D10_Result Find(const sub_0000000140477D10_Key& tKey);   // 0x0000000140478500
    // iblis: differs labelled Win64 const-key-reference physical view, as verified23D9F0: same R8 pointer, local key unused after Find; no callee immutability/clobber claim.
};

extern bool g_0000000141DEBF76;   // 0x0000000141DEBF76
extern sub_0000000140477D10_Table g_000000014190A3C0;   // 0x000000014190A3C0
extern sub_0000000140477D10_Table g_000000014190A3E0;   // 0x000000014190A3E0
extern unsigned short g_000000014189F6E4;   // 0x000000014189F6E4

// 0x0000000140215BE0
void DATATBLS_LoadRareSuffix_PrefixTxt(unsigned char version){
 DataTables*table=GetTables(version);
 Field fields[]={
  {"name",1,31,0x26,nullptr},{"version",3,0,0xE,nullptr},
  {"itype1",15,0,0x10,&table->itemTypes},{"itype2",15,0,0x12,&table->itemTypes},
  {"itype3",15,0,0x14,&table->itemTypes},{"itype4",15,0,0x16,&table->itemTypes},
  {"itype5",15,0,0x18,&table->itemTypes},{"itype6",15,0,0x1A,&table->itemTypes},
  {"itype7",15,0,0x1C,&table->itemTypes},{"etype1",15,0,0x1E,&table->itemTypes},
  {"etype2",15,0,0x20,&table->itemTypes},{"etype3",15,0,0x22,&table->itemTypes},
  {"etype4",15,0,0x24,&table->itemTypes},{"end",0,0,0,nullptr}
 };
 {
  Array suffix=LoadRows(version,"RareSuffix",fields);
  Array prefix=LoadRows(version,"RarePrefix",fields);
  sub_000000014021F2D0(&table->rare,suffix.size+prefix.size);
  table->suffix=table->rare.data;
  memcpy(table->suffix,suffix.data,suffix.size*sizeof(Record));
  table->prefix=table->suffix+suffix.size;
  memcpy(table->prefix,prefix.data,prefix.size*sizeof(Record));
 }
 Record*first=table->rare.data;
 Record*end=first+table->rare.size;
 if(first==end)return;
 auto strings=g_0000000141DEBF76?&g_000000014190A3C0:&g_000000014190A3E0;
 unsigned short fallback=g_000000014189F6E4;
 for(auto record=first;record!=end;++record){
  char*name=record->szName;
  sub_0000000140477D10_Key key(name);
  auto result=strings->Find(key);
  record->wStringId=result.pEntry?result.pEntry->nValue:fallback;
 }
}
