#include "D2Assert.h"
// Full primary MonsterTbls.cpp3099 LoadMonPreset; current dynamic act section/count vectors replace fixedfive arrays.
// Exact ActInfo/LoadSomeTxts independently proves dataset act count at108; complete primary place-link callback remains address-only.
using Size=unsigned long long;
inline void*operator new(Size,void*p)noexcept{return p;}
extern "C" void*memcpy(void*,const void*,Size);
extern "C" void*memset(void*,int,Size);
#pragma intrinsic(memcpy,memset)
struct D2BinFieldStrc{const char*name;int type,length;Size offset;void*link;};
struct Preset{unsigned char act,type;unsigned short place;};
static_assert(sizeof(Preset)==4,"actual primary/current preset row");
struct Rows{void*data;Size size,capacity;__forceinline Rows():data(nullptr),size(0),capacity(0){}};
struct IntArray{int*data;Size size,capacity;};
struct PointerRange{Preset**first,**middle,**last;};
struct PointerArray{Preset**data;Size size,capacity;PointerRange Insert(Preset**,Size); // 0x00000001400E8D90
// Inferred ordinary vector insertion role from complete modernized primary parent: allactualRCX/RDXhiddenoutput/R8position/R9count retained,3pointer range output. No body/parity claim.
};
void sub_0000000140275110(IntArray*,Size,const int*); // 0x0000000140275110
// Inferred ordinary count-vector resize/fill role from complete primary parent and fullcurrentcount+zero-reference flow; no body/parity claim.
struct Callback{struct Functor{void*vtable;Rows*rows;Functor(){}};union{Functor object;void*words[5];};__forceinline Callback(void*v,Rows*r):object(){object.rows=r;object.vtable=v;}};
extern void*g_0000000141639C50[]; // 0x0000000141639C50
extern char MonPresetPlaceLinker; // 0x0000000140272670
// Address-only full primary MonsterTbls3061 place parser role; no callback ABI/body reconstruction.
void DATATBLS_CompileTxt(unsigned char,const char*,const char*,const char*,D2BinFieldStrc*,Size,Callback*); // 0x0000000140203F60
// iblis: differs actual concrete32B fields/40B row-callback views, allseven inputs retained.
void sub_0000000140208280(Rows*,Rows*); // 0x0000000140208280
// iblis: differs same physical24B row-vector prefix for actual4B preset record, formerlyArray_1408E3320.
struct IAllocator_415AEB00;struct AllocatorVTable{void*slots[4];void(*Free)(IAllocator_415AEB00*,void*);};struct IAllocator_415AEB00{AllocatorVTable*pVtbl;};
IAllocator_415AEB00*sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Tables{char beforeActCount[0x108];Size actCount;char toPresets[0x1010-0x110];Rows presets;PointerArray sections;char toCounts[0x1068-0x1040];IntArray counts;};
static_assert(sizeof(Tables)==0x1080,"current known prefix ends at count-vector");
struct D2DataTablesSlotStrc{Tables*table;void*other;};extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
// iblis: differs actual16B dataset slots and source-proven act/preset/section/count fields.
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].table;}
__forceinline void FreeVector(Rows*v){if(!(v->capacity&0x8000000000000000ull)){void*memory=v->data;auto a=sub_0000000140B3AC60();a->pVtbl->Free(a,memory);v->data=nullptr;}}
inline Preset**End(PointerArray*a){return a->data+a->size;}
inline void Erase(PointerArray*a,Preset**first,Preset**last){auto end=End(a);if(first!=last){auto n=end-last;memcpy(first,last,n*sizeof(Preset*));a->size=(first+n)-a->data;}}
// Ordinary generic resize: insertion exposes construction/reused ranges. Begin trivial pointer lifetimes before assignment.
__forceinline void ResizeSections(PointerArray*a,Size n){
 if(n<a->size)Erase(a,a->data+n,End(a));
 else if(n>a->size){auto range=a->Insert(End(a),n-a->size);auto middle=range.middle;auto p=range.first;long long count=middle-range.first;
 // non-original: explicit standard-library-style trivial pointer zero-initialization fast path.
 // Begin lifetimes before byte clearing; Win64 all-bits-zero is the actual null pointer representation.
 if(count>0){for(long long i=0;i<count;++i)new(p+i)Preset*;memset(p,0,static_cast<Size>(count)*sizeof(Preset*));}
 // Number of pointer slots whose first byte lies before the range end (equal to last-middle on valid aligned ranges).
 Size fillCount=middle<range.last?(reinterpret_cast<Size>(range.last)-reinterpret_cast<Size>(middle)+sizeof(Preset*)-1)/sizeof(Preset*):0;
 if(fillCount)memset(middle,0,fillCount*sizeof(Preset*));
 }
}
// 0x0000000140272730
void sub_0000000140272730(unsigned char version){
 D2BinFieldStrc fields[]={{"Act",4,0,0,nullptr},{"Place",26,0,0,&MonPresetPlaceLinker},{"end",0,0,0,nullptr}};
 auto table=GetTables(version);
 Rows*presets;
 {
  Rows rows;Callback callback(g_0000000141639C50,&rows);
  DATATBLS_CompileTxt(version,"MonPreset","MonPreset","MonPreset",fields,4,&callback);
  Rows result;sub_0000000140208280(&result,&rows);FreeVector(&rows);
  presets=&table->presets;
  if(presets!=&result){FreeVector(presets);sub_0000000140208280(presets,&result);}
  if(!(result.capacity&0x8000000000000000ull)){auto a=sub_0000000140B3AC60();a->pVtbl->Free(a,result.data);}
 }
 long long nActs=static_cast<int>(g_aDataTables[version].table->actCount);
 auto sections=&table->sections;
 ResizeSections(sections,static_cast<Size>(nActs));
 int zero=0;auto counts=&table->counts;sub_0000000140275110(counts,static_cast<Size>(nActs),&zero);
 auto first=static_cast<Preset*>(presets->data),last=first+presets->size;
 sections->data[0]=first;
 int act=0,actRecords=0;
 for(;first!=last;++first){
  while(first->act>act+1){if(act<nActs)counts->data[act]=actRecords;++act;actRecords=0;if(act<nActs)sections->data[act]=first;}
  ++actRecords;
 }
 if(act<nActs)counts->data[act]=actRecords;
}
