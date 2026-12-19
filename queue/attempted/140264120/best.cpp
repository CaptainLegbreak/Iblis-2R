// iblis: std:c++17
#include "D2Assert.h"
// Source: complete ItemTbls1669, modern32B schema/40B callable/24B rows from supported2FB1D0.
using Size=unsigned long long;
struct IAllocator_415AEB00;
struct AllocatorVTable {void* slots[4];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00 {AllocatorVTable* vtable;};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Gamble {unsigned code,level;int id;};
struct RowsStorage{Gamble*data;Size size;long long capacity;__forceinline RowsStorage(){data=nullptr;size=0;capacity=0;}};
// Non-original separate destruction views over the identical actual24B vector
// prefix. Internal parse storage snapshots before GetAllocator; returned value
// destroys after obtaining it, as independently exact LoadSomeTxts23DC40.
struct Rows:RowsStorage{
 Rows(RowsStorage&&); // 0x0000000140268570
 // iblis: differs source-storage base view, same real two-pointer move-constructor ABI and24B prefix; complete ordinary ctor audited, no body/clobber claim.
 __forceinline Rows(Rows&&other):Rows(static_cast<RowsStorage&&>(other)){}
 __forceinline ~Rows(){if(!(capacity&0x8000000000000000ULL)){auto a=sub_0000000140BB4BD0();a->vtable->Free(a,data);}}
};
__forceinline void FreeInput(RowsStorage&rows){if(!(rows.capacity&0x8000000000000000ULL)){void*memory=rows.data;auto a=sub_0000000140BB4BD0();a->vtable->Free(a,memory);rows.data=nullptr;}}

// Actual direct value-return shape: local input owns its snapshot-first cleanup.
struct RowsInput:RowsStorage{__forceinline ~RowsInput(){FreeInput(*this);}};
struct Callback {
 struct Functor {void*vtable;void*rows;Functor(){}};
 union {Functor object;void*storage[5];};
 // Actual active16B functor within40B callable, proven by supported93847 and exact loaders.
 __forceinline Callback(void*v,void*r):object(){object.rows=r;object.vtable=v;}
};
extern void* g_0000000141728298[]; // 0x0000000141728298
struct Field {
 const char* name;
 int type,length;
 Size offset;void* link;
};
void sub_00000001402492B0(unsigned char,const char*,const char*,const char*,Field*,Size,Callback*); // 0x00000001402492B0
// iblis: differs typed current32B schema/40B callable, physical seven-slot CompileTxt API unchanged.
struct IntArray_00000001402675C0 {int* data;Size size;long long capacity;};
void sub_0000000140265FD0(IntArray_00000001402675C0*,Size); // 0x0000000140265FD0
struct Table_1407D2F30;
int sub_00000001407D2F30(const Table_1407D2F30*,unsigned); // 0x00000001407D2F30
struct Item {char gap[0x10D];unsigned char level;char rest[0x1C0-0x10E];};
struct DataTables {char gap[0x258];Table_1407D2F30* linker;char gap2[0x15C0-0x260];Item* items;char gap3[0x16D8-0x15C8];IntArray_00000001402675C0 selection;int limits[100];};
struct D2DataTablesSlotStrc {DataTables* table;void* other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
// iblis: differs typed current item/gamble table fields, identical16B dataset slots.
__forceinline DataTables* GetTables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].table;}
__forceinline Rows LoadRows(unsigned char version,Field* fields){
 RowsInput rows;{Callback callback(g_0000000141728298,&rows);
 sub_00000001402492B0(version,"gamble","gamble","gamble",fields,12,&callback);}
 // non-original: callback lifetime ends after CompileTxt, before moving the completed rows.
 return Rows(static_cast<RowsStorage&&>(rows));
}
extern "C" void qsort(void*,Size,Size,int(*)(const void*,const void*));
// 0x0000000140264100
int DATATBLS_CompareGambleTxtRecords(const void* a,const void* b){
 unsigned first=static_cast<const Gamble*>(a)->level,second=static_cast<const Gamble*>(b)->level;
 if(first>second)return 1;
 if(first<second)return -1;
 return 0;
}
// 0x0000000140264120
void DATATBLS_LoadGambleTxt(unsigned char version){
 Field fields[]={{"code",9,0,0,nullptr},{"end",0,0,0,nullptr}};
 DataTables* table=GetTables(version);
 Rows rows=LoadRows(version,fields);
 Size count=rows.size;
 if(count){
  sub_0000000140265FD0(&table->selection,count);
  Gamble* records=rows.data;
  Gamble* end=records+count;
  for(auto record=records;record!=end;++record){
   auto tables=GetTables(version);
   int id=sub_00000001407D2F30(tables->linker,record->code);
   Item* item;
   D2_ASSERT(id>=0&&(item=&tables->items[id])!=nullptr);
   record->level=item->level;record->id=id;
  }
  qsort(records,count,sizeof(Gamble),DATATBLS_CompareGambleTxtRecords);
  for(Size i=0;i<table->selection.size;++i)table->selection.data[i]=records[i].id;
 }
 table->limits[0]=2;
 for(Size i=1;i<100;++i){
  table->limits[i]=static_cast<int>(table->selection.size);
  for(Size j=0;j<table->selection.size;++j){
   if(i<rows.data[j].level){table->limits[i]=static_cast<int>(j);break;}
  }
 }
}
