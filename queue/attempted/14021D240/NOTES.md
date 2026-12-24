
## 2r-cl1 (claude), 2026-12-11 18:44:42

DATATBLS loader frame as 0x14021A860 (queue/attempted/14021A860/NOTES.md). Blocked on the D2BinFieldStrc table init: the original writes every field with its own scalar store (0x14021D240 even fills the table before the version assert); ours merges the zero pair at +0x10/+0x18 into movdqa. Tried on 0x14021A860: __int64/int offset, int pad, NSDMI, ctor (init list and body), per-member assignment, #pragma pack 1/4/8, /Os /O1 /Oi- /Ob1 and a real /GL+/LTCG link (scratch): all merge.

## 2r-8hy5 (claude), 2026-12-14 16:30:35

Not worked in depth: large data-table loader: needs the D2R x64 sgtDataTables layout first (no DATATBLS loader matched yet); draft does not compile. Only the brief starter was compiled.

## 2r-mkh0 (esk), 2026-12-19 03:58:41

First complete Gamble source, primary ItemTbls1669 + modern40B callback/24B row vector source2FB1D0. Current complete flow confirms12B rows, table items258/15C0/selection16D8/limits16F0, actual matched7D2F30 two-formal binary-search API (not obsolete classic thirdflag). Actual row move-constructor entry268570 is opaque; class ctor declaration preserves observed two-pointer member ABI without invented body/clobbers. Actual classic CompareGamble17B is independently EQUAL at264100 on all five stock compiles; caller remains NOT EQUAL. Baseline1399raw/1385normalized vs1380, frameF8vsD8; callback and returned row-result homes remain distinct while native reuses callback storage. Ending callback scope before move same body. Capturing rows.count before real Resize and record base after Resize gives1382raw but1368normalized, with different GPR phases; tool best1002 is NOT two differing bytes or a near-exact body. Delaying base snapshot until after per-row loop1398raw/1384norm. Explicit physical out-result move API +manual vector frees1427raw/1413norm worse, discarded. Complete qsort/selection/100 choose-limit source loop retained, native unroll11 emerges naturally. No padding, union overlay, checker/flags changes. True full move-ctor body may remove conservative address escape/reload assumptions; none supplied or fabricated. Retained count-and-base variant has recorded honest normalized1368 result.

## 2r-lanes0709-esk (esk), 2026-12-19 06:24:09

Fresh-owner permitted source-led retry, full primary ItemTbls source and current whole ordinary gameplay-data flow corroborated. Started from ACTUAL queue best (work ATTEMPTS was stale); read complete prior root notes. No old flags/pack/LTCG/string-count steering reproduced. New real PLAIN32B Field and active typed16B Functor in actual40B callback replace prior qualified/packed Field and raw words/tag model. Actual GetTables and physical allocator remain, actual32B string lookup Result where used. Two ordinary source-only row-constructor ABI audits268D70/268570 establish real complete POD-vector operations with allocator only; no protected/network/unknown-body work.

One builder comment assertion failed before source writes; dependent old shell still recompiled inherited own sources once per lane. Those are repeated baselines, NOT new hypotheses. Subsequent edits compiled only after builder exit0. No unowned compile/edits, checker/tool/image/settings/flags changes, padding, fake clobbers or deleted setup/null guards.

Gamble: prior1368normalized/native1380 closest source. Plain Field/typedFunctor is same1368, frameF8/nativeD8. Actual complete visible moveCtor diagnostic1394RAW also produced relocated-position mismatch and did not establish helper parity, discarded. Source-coherent input-before/returned-after destruction views from independently exact23DC40 give1365normalized (1379RAW), stillF8frame and many home/RA/selection phases. Named-result vs direct-prvalue and C++17 identical. Independently marked CompareGamble264100 stays17B EQUAL in every valid probe; caller is NEVER EQUAL. Preferred plain/typedCallback original-ABI opaque-ctor1368 baseline restored below. Tool best1001 refers RAW length1379/1380; normalized1365 is not a one-byte hit.

Correct complete preferred source (C++ only, no byte/disassembly/object artifacts):

```cpp
#include "D2Assert.h"
// Source: complete ItemTbls1669, modern32B schema/40B callable/24B rows from supported2FB1D0.
using Size=unsigned long long;
struct IAllocator_415AEB00;
struct AllocatorVTable {void* slots[4];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00 {AllocatorVTable* vtable;};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Gamble {unsigned code,level;int id;};
struct Rows {
 Gamble* data;Size size;long long capacity;
 __forceinline Rows():data(nullptr),size(0),capacity(0){}
 Rows(Rows&&); // 0x0000000140221690
 __forceinline ~Rows(){if(!(capacity&0x8000000000000000)){void* memory=data;auto a=sub_0000000140B3AC60();a->vtable->Free(a,memory);data=nullptr;}}
};
struct Callback {
 struct Functor {void*vtable;void*rows;Functor(){}};
 union {Functor object;void*storage[5];};
 // Actual active16B functor within40B callable, proven by supported93847 and exact loaders.
 __forceinline Callback(void*v,void*r):object(){object.rows=r;object.vtable=v;}
};
extern void* g_000000014163BFD0[]; // 0x000000014163BFD0
struct Field {
 const char* name;
 int type,length;
 Size offset;void* link;
};
void sub_0000000140203F60(unsigned char,const char*,const char*,const char*,Field*,Size,Callback*); // 0x0000000140203F60
// iblis: differs typed current32B schema/40B callable, physical seven-slot CompileTxt API unchanged.
struct IntArray_00000001402206E0 {int* data;Size size;long long capacity;};
void sub_000000014021F0F0(IntArray_00000001402206E0*,Size); // 0x000000014021F0F0
struct Table_140761FF0;
int sub_0000000140761FF0(const Table_140761FF0*,unsigned); // 0x0000000140761FF0
struct Item {char gap[0x10D];unsigned char level;char rest[0x1C0-0x10E];};
struct DataTables {char gap[0x258];Table_140761FF0* linker;char gap2[0x15C0-0x260];Item* items;char gap3[0x16D8-0x15C8];IntArray_00000001402206E0 selection;int limits[100];};
struct D2DataTablesSlotStrc {DataTables* table;void* other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
// iblis: differs typed current item/gamble table fields, identical16B dataset slots.
__forceinline DataTables* GetTables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].table;}
__forceinline Rows LoadRows(unsigned char version,Field* fields){
 Rows rows;{Callback callback(g_000000014163BFD0,&rows);
 sub_0000000140203F60(version,"gamble","gamble","gamble",fields,12,&callback);}
 // non-original: callback lifetime ends after CompileTxt, before moving the completed rows.
 return static_cast<Rows&&>(rows);
}
extern "C" void qsort(void*,Size,Size,int(*)(const void*,const void*));
// 0x000000014021D220
int DATATBLS_CompareGambleTxtRecords(const void* a,const void* b){
 unsigned first=static_cast<const Gamble*>(a)->level,second=static_cast<const Gamble*>(b)->level;
 if(first>second)return 1;
 if(first<second)return -1;
 return 0;
}
// 0x000000014021D240
void DATATBLS_LoadGambleTxt(unsigned char version){
 Field fields[]={{"code",9,0,0,nullptr},{"end",0,0,0,nullptr}};
 DataTables* table=GetTables(version);
 Rows rows=LoadRows(version,fields);
 Size count=rows.size;
 if(count){
  sub_000000014021F0F0(&table->selection,count);
  Gamble* records=rows.data;
  Gamble* end=records+count;
  for(auto record=records;record!=end;++record){
   auto tables=GetTables(version);
   int id=sub_0000000140761FF0(tables->linker,record->code);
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

```
