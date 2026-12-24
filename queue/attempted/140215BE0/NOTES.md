
## 2r-cl1 (claude), 2026-12-11 18:44:35

DATATBLS loader frame as 0x14021A860 (queue/attempted/14021A860/NOTES.md). Blocked on the D2BinFieldStrc table init: the original writes every field with its own scalar store (0x14021D240 even fills the table before the version assert); ours merges the zero pair at +0x10/+0x18 into movdqa. Tried on 0x14021A860: __int64/int offset, int pad, NSDMI, ctor (init list and body), per-member assignment, #pragma pack 1/4/8, /Os /O1 /Oi- /Ob1 and a real /GL+/LTCG link (scratch): all merge.

## 2r-8hy5 (claude), 2026-12-14 16:30:22

Not worked in depth. Large 1.14d-paired loader (140215BE0) whose body needs the D2R x64 layout of sgtDataTables and several cross-file inlined callees; codex_convert draft does not compile (undeclared D2ExperienceDataTbl and others) and its table offsets are 1.14d predictions. No DATATBLS loader is matched yet, so the shared data-table layout is the first job before any of these.

## 2r-mkh0 (esk), 2026-12-19 03:58:02

First complete rare suffix/prefix source, full primary ItemTbls848. Current schema14x32/record72, itemtypes1360, mergedvector1638/suffix1650/prefix1658, actual matched Resize2661B0 canonical Array/72B Record retained. Complete40B callback/24B row vectors with opaque real move-ctor268D70; two actual compile calls RareSuffix/RarePrefix, combined resize+two memcpy, prefix then suffix frees before string pass. Existing matched4C3BF0 proves full32B Find result/16B key and nullable fallback. Baseline1365raw/1358normalized vs1327. Current explicit table/default snapshot before string pass1356raw/1349normalized; two grounded source probes. Scalar schema and real expired callback/vector home reuse remain compiler-source gates, not solved by invented padding/overlap. No callee body/clobber parity claims or checker/flags changes. Supported current layout and complete sources now replace prior3B starter-only attempts.

## 2r-lanes0709-esk (esk), 2026-12-19 06:23:59

Fresh-owner permitted source-led retry, full primary ItemTbls source and current whole ordinary gameplay-data flow corroborated. Started from ACTUAL queue best (work ATTEMPTS was stale); read complete prior root notes. No old flags/pack/LTCG/string-count steering reproduced. New real PLAIN32B Field and active typed16B Functor in actual40B callback replace prior qualified/packed Field and raw words/tag model. Actual GetTables and physical allocator remain, actual32B string lookup Result where used. Two ordinary source-only row-constructor ABI audits268D70/268570 establish real complete POD-vector operations with allocator only; no protected/network/unknown-body work.

One builder comment assertion failed before source writes; dependent old shell still recompiled inherited own sources once per lane. Those are repeated baselines, NOT new hypotheses. Subsequent edits compiled only after builder exit0. No unowned compile/edits, checker/tool/image/settings/flags changes, padding, fake clobbers or deleted setup/null guards.

Rare: prior1349normalized/native1327. New plain schema/typedFunctor1335; actual supported StringView constructor + labelled Win64 const-key-reference physical view1331. Actual full primary72B Record fields (three unknownDWORDs, string/version/items/name) replace old byte payload, code1331 unchanged. Frame2A8/native298, many schema/home/pointer phases remain; not4 differing bytes. Full visible noinline moveCtor diagnostic changed1300 but neither helper nor caller parity established, discarded (not a partial clobber claim). Source-coherent input-before/returned-after destruction views from independently exact23DC40 give1318normalized, still2A8frame and broad differences. Named-result vs direct-prvalue and C++17 are identical there. Preferred plain/actual-Record/actual-StringView opaque-ctor1331 baseline restored below. Automatic score can favor1325RAW vs1327, but its normalized body is1318 and is not an isolated2B hit.

Correct complete preferred source (C++ only, no byte/disassembly/object artifacts):

```cpp
#include "D2Assert.h"
// Complete ItemTbls848 two-stage rare affix load; modern32B schemas/40B callback from supported2FB1D0.
using Size=unsigned long long;
extern "C" Size strlen(const char*);
extern "C" void* memcpy(void*,const void*,Size);
struct IAllocator_415AEB00;
struct AllocatorVTable {void* slots[4];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00 {AllocatorVTable* vtable;};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
// Actual primary ItemTbls.cpp80/D2MOO ItemsTbls.h51,72B POD metadata record.
struct Record {unsigned unknown[3];unsigned short wStringId,wVersion,wIType[7],wEType[4];char szName[32];unsigned short pad46;};
struct Array {
 Record*data;Size size;Size capacity:63;Size notOwned:1;
 __forceinline Array():data(nullptr),size(0),capacity(0),notOwned(0){}
 Array(Array&&); // 0x0000000140221E90
 __forceinline ~Array(){if(!notOwned){void* memory=data;auto a=sub_0000000140B3AC60();a->vtable->Free(a,memory);data=nullptr;}}
};
void sub_000000014021F2D0(Array*,Size); // 0x000000014021F2D0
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
 Array rows;
 {Callback callback(g_000000014163C090,&rows);
  sub_0000000140203F60(version,name,name,name,fields,72,&callback);
 }
 return static_cast<Array&&>(rows);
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

```
