#include "D2Assert.h"
// Complete primary LvlTbls483 level-type load/path-prefix flow. Modern packed1921B record removes obsolete Expansion field.
using Size=unsigned long long;
struct D2BinFieldStrc{const char*name;int type,length;Size offset;void*link;};
struct D2VectorStrc{void*pData;Size nSize;Size nCapacity;__forceinline D2VectorStrc():pData(nullptr),nSize(0),nCapacity(0){}};
struct Callback {
 struct Functor{void* vtable;D2VectorStrc* rows;Functor(){}};
 union{Functor object;void* words[5];};
 // Actual40B inline capacity and vector-before-vtable constructor from supported2FB1D0.
 __forceinline Callback(void*v,D2VectorStrc*r):object(){object.rows=r;object.vtable=v;}
};
extern void* g_000000014172A298[]; // 0x000000014172A298
struct IAllocator_415AEB00;
struct AllocatorVTable{void*slots[4];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00{AllocatorVTable*pVtbl;};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
void sub_00000001402492B0(unsigned char,const char*,const char*,const char*,D2BinFieldStrc*,Size,Callback*); // 0x00000001402492B0
// iblis: differs current typed32B schema/40B callback views, all seven actual CompileTxt slots.
void sub_00000001402A4540(D2VectorStrc*,D2VectorStrc*); // 0x00000001402A4540
// iblis: differs the same object, seen through the types this unit names
struct Tables{char gap[0x18B0];D2VectorStrc levels;};
struct LevelType{char files[32][60];unsigned char act;};
extern "C" Size strlen(const char*);
extern "C" void* memcpy(void*,const void*,Size);
#pragma intrinsic(strlen,memcpy)
int sub_00000001402A4F30(char*,const char*,...); // 0x00000001402A4F30
// non-original header-light spelling of the real scalar std::min template; stock SDK discovery cannot find the staged UCRT headers.
// Complete private helper parity is required before trusting its ABI/clobbers.
template<class T> __forceinline const T& Minimum(const T&a,const T&b){return b<a?b:a;}
__forceinline void CopyPath(char* dest,const char* source){Size count=Minimum<Size>(59,strlen(source));memcpy(dest,source,count);dest[count]=0;}
// Complete actual matched helper source2A0710, copied with internal linkage so IPRA can observe its unused first formal.
static __declspec(noinline) void sub_00000001402A0710(void*,char*);
// 0x00000001402A0710
void sub_00000001402A0710(void*,char*path){
 const auto length=strlen(path);
 if(length){auto p=path;auto remaining=length;for(;remaining;--remaining,++p)if(*p=='/')*p='\\';
  if(length>1){char full[60];sub_00000001402A4F30(full,"%s\\%s","data\\global\\tiles",path);CopyPath(path,full);}
 }
}
struct D2DataTablesSlotStrc{Tables*table;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
// iblis: differs actual overlay/sound fields, identical16B dataset slots.
__forceinline void FreeVector(D2VectorStrc*v){if(!(v->nCapacity&0x8000000000000000)){void*memory=v->pData;auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,memory);v->pData=nullptr;}}
// 0x00000001402A07E0
void DATATBLS_LoadLevelTypesTxt(unsigned char version){
 D2BinFieldStrc fields[]={
 {"File 1",1,59,0,nullptr},
 {"File 2",1,59,60,nullptr},
 {"File 3",1,59,120,nullptr},
 {"File 4",1,59,180,nullptr},
 {"File 5",1,59,240,nullptr},
 {"File 6",1,59,300,nullptr},
 {"File 7",1,59,360,nullptr},
 {"File 8",1,59,420,nullptr},
 {"File 9",1,59,480,nullptr},
 {"File 10",1,59,540,nullptr},
 {"File 11",1,59,600,nullptr},
 {"File 12",1,59,660,nullptr},
 {"File 13",1,59,720,nullptr},
 {"File 14",1,59,780,nullptr},
 {"File 15",1,59,840,nullptr},
 {"File 16",1,59,900,nullptr},
 {"File 17",1,59,960,nullptr},
 {"File 18",1,59,1020,nullptr},
 {"File 19",1,59,1080,nullptr},
 {"File 20",1,59,1140,nullptr},
 {"File 21",1,59,1200,nullptr},
 {"File 22",1,59,1260,nullptr},
 {"File 23",1,59,1320,nullptr},
 {"File 24",1,59,1380,nullptr},
 {"File 25",1,59,1440,nullptr},
 {"File 26",1,59,1500,nullptr},
 {"File 27",1,59,1560,nullptr},
 {"File 28",1,59,1620,nullptr},
 {"File 29",1,59,1680,nullptr},
 {"File 30",1,59,1740,nullptr},
 {"File 31",1,59,1800,nullptr},
 {"File 32",1,59,1860,nullptr},
 {"Act",4,0,1920,nullptr},
 {"end",0,0,0,nullptr}
 };
 D2_ASSERT(version>=1&&version<=3);
 auto table=g_aDataTables[version].table;
 D2VectorStrc*target;
 {
  D2VectorStrc rows;Callback callback(g_000000014172A298,&rows);
  sub_00000001402492B0(version,"LvlTypes","LvlTypes","LvlTypes",fields,1921,&callback);
  D2VectorStrc result;sub_00000001402A4540(&result,&rows);FreeVector(&rows);
  target=&table->levels;
  if(target!=&result){FreeVector(target);sub_00000001402A4540(target,&result);}
  if(!(result.nCapacity&0x8000000000000000)){auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,result.pData);}
 }
 auto first=static_cast<LevelType*>(target->pData);
 auto end=first+target->nSize;
 for(auto record=first;record!=end;++record){
  // non-original: same32 filenames as an unsigned pointer-width countdown, no index consumed by the body.
  // non-original: the value held in a class of one member, which settles the registers
  struct Value_path_0_1402A07E0 { char* v; }; Value_path_0_1402A07E0 tValue_path; tValue_path.v =record->files[0]; char*& path = tValue_path.v;
  for(Size remaining=32;remaining;--remaining,path+=60){
   // Canonical first argument is retained; actual matched helper's complete body proves it unused.
   sub_00000001402A0710(const_cast<char*>("data\\global\\tiles"),path);
  }
 }

}
