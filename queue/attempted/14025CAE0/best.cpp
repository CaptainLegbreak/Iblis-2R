#include "D2Assert.h"
// Complete ItemTbls848 two-stage rare affix load; modern32B schemas/40B callback from supported2FB1D0.
using Size=unsigned long long;
extern "C" Size strlen(const char*);
extern "C" void* memcpy(void*,const void*,Size);
struct IAllocator_415AEB00;
struct AllocatorVTable {void* slots[4];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00 {AllocatorVTable* vtable;};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Record {unsigned char bytes[72];};
struct Array {
 Record*data;Size size;Size capacity:63;Size notOwned:1;
 __forceinline Array():data(nullptr),size(0),capacity(0),notOwned(0){}
 Array(Array&&); // 0x0000000140268D70
 __forceinline ~Array(){if(!notOwned){void* memory=data;auto a=sub_0000000140BB4BD0();a->vtable->Free(a,memory);data=nullptr;}}
};
void sub_00000001402661B0(Array*,Size); // 0x00000001402661B0
struct Callback {union{void* storage[5];Size tag;};};
extern void* g_00000001417283B8[]; // 0x00000001417283B8
struct Field {const char* name;int type,length;volatile Size offset;void* volatile link;};
// non-original: selected volatile schema stores preserve individual offset/link initialization.
void sub_00000001402492B0(unsigned char,const char*,const char*,const char*,Field*,Size,Callback*); // 0x00000001402492B0
// iblis: differs typed current32B schema/40B callback, seven-slot physical API unchanged.
struct DataTables {
 char gap[0x1360];void* itemTypes;
 char gap2[0x1638-0x1368];Array rare;Record* suffix;Record* prefix;
};
struct D2DataTablesSlotStrc{DataTables*table;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
// iblis: differs typed current rare-vector and item-type linker views; identical16B slots.
__forceinline DataTables* GetTables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].table;}
__forceinline Array LoadRows(unsigned char version,const char*name,Field*fields){
 Array rows;
 {Callback callback;callback.tag=1;
  // non-original: fixed16B functor uses proven actual40B inline storage.
  void**f=callback.storage;f[1]=&rows;f[0]=g_00000001417283B8;
  sub_00000001402492B0(version,name,name,name,fields,72,&callback);
 }
 return static_cast<Array&&>(rows);
}
struct sub_00000001404C3BF0_Key
{
    void* pFirst;    // 0x00
    void* pSecond;   // 0x08
};

struct sub_00000001404C3BF0_Entry
{
    char aUnk00[0x18];
    unsigned short nValue;   // 0x18
};

struct sub_00000001404C3BF0_Result
{
    sub_00000001404C3BF0_Entry* pEntry;   // 0x00
    void* pNode;                          // 0x08
    void* aUnk10[2];                      // 0x10
};

struct sub_00000001404C3BF0_Table
{
    char aUnk00[0x20];
    sub_00000001404C3BF0_Result Find(sub_00000001404C3BF0_Key tKey);   // 0x00000001404C4480
};

extern bool g_0000000141EDB11E;   // 0x0000000141EDB11E
extern sub_00000001404C3BF0_Table g_00000001419F95B0;   // 0x00000001419F95B0
extern sub_00000001404C3BF0_Table g_00000001419F95D0;   // 0x00000001419F95D0
extern unsigned short g_000000014198E774;   // 0x000000014198E774

// 0x000000014025CAE0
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
  sub_00000001402661B0(&table->rare,suffix.size+prefix.size);
  table->suffix=table->rare.data;
  memcpy(table->suffix,suffix.data,suffix.size*sizeof(Record));
  table->prefix=table->suffix+suffix.size;
  memcpy(table->prefix,prefix.data,prefix.size*sizeof(Record));
 }
 Record*first=table->rare.data;
 Record*end=first+table->rare.size;
 if(first==end)return;
 auto strings=g_0000000141EDB11E?&g_00000001419F95B0:&g_00000001419F95D0;
 unsigned short fallback=g_000000014198E774;
 for(auto record=first;record!=end;++record){
  char*name=reinterpret_cast<char*>(record->bytes+0x26);
  Size length=*name?strlen(name):0;
  sub_00000001404C3BF0_Key key{name,reinterpret_cast<void*>(length)};
  auto result=strings->Find(key);
  *reinterpret_cast<unsigned short*>(record->bytes+0xC)=result.pEntry?result.pEntry->nValue:fallback;
 }
}
