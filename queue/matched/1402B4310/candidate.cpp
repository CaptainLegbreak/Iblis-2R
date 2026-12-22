// Source by chat 2r-mkh0 (esk), released as a near miss; it matches since match.py learned more of what link-time code generation does.
#include "D2Assert.h"
// Complete primary MonsterTbls2014 SuperUniques adapted to current52B schema/postpass; actual32B Field/40Bcallback/24B row-vector source. All actual asserts retained.
using Size=unsigned long long;
struct D2BinFieldStrc{const char*name;int type,length;Size offset;void*link;};
struct D2VectorStrc{void*pData;Size nSize;Size nCapacity;__forceinline D2VectorStrc():pData(nullptr),nSize(0),nCapacity(0){}};
struct Callback {
 struct Functor{void* vtable;D2VectorStrc* rows;Functor(){}};
 union{Functor object;void* words[5];};
 // Actual40B inline capacity and vector-before-vtable constructor from supported2FB1D0.
 __forceinline Callback(void*v,D2VectorStrc*r):object(){object.rows=r;object.vtable=v;}
};
extern void* g_000000014172A538[]; // 0x000000014172A538
struct IAllocator_415AEB00;
struct AllocatorVTable{void*slots[4];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00{AllocatorVTable*pVtbl;};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
void DATATBLS_CompileTxt(unsigned char,const char*,const char*,const char*,D2BinFieldStrc*,Size,Callback*); // 0x00000001402492B0
// iblis: differs current typed32B schema/40B callback views, all seven actual CompileTxt slots.
struct Array_14024D750;
void sub_000000014024D750(Array_14024D750* pThis, Array_14024D750* pOther);   // 0x000000014024D750
struct Record{unsigned short id,name,nameCache;unsigned short alignment;int monClass,hc;unsigned char mods[3];unsigned char pad13;int monSound,minGroup,maxGroup;unsigned char autoPos,stacks,replaceable,utrans[3];unsigned short tc[6];};
static_assert(sizeof(Record)==52,"current source record");
struct Tables{char before[0x10B0];D2VectorStrc uniques;void*uniqueLink;unsigned short ids[66];};
struct D2DataTablesSlotStrc{Tables*table;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
// iblis: differs actual overlay/sound fields, identical16B dataset slots.
__forceinline void FreeVector(D2VectorStrc*v){if(!(v->nCapacity&0x8000000000000000)){void*memory=v->pData;auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,memory);v->pData=nullptr;}}
struct Table_00000001407D2ED0;
Table_00000001407D2ED0* CreateLinker();   // 0x00000001407D2ED0
unsigned short ParseString(char const*);   // 0x000000014023D9F0
void sub_00000001402BD020(D2VectorStrc*,Size); // 0x00000001402BD020
// iblis: differs same proven52B record vector resize; first24B fields/count ABI identical to matched Array.
// 0x00000001402B4310
void DATATBLS_LoadSuperUniquesTxt(unsigned char version){
 // non-original: exactly the same1..3 dataset predicate in its observed unsigned-byte range representation.
 D2_ASSERT(static_cast<unsigned char>(version-1)<=2);
 auto table=g_aDataTables[version].table;
 D2BinFieldStrc fields[]={
{ "Superunique",17,0,0,&table->uniqueLink },
{ "Name",24,0,2,(void*)ParseString },
{ "Class",21,0,8,(char*)table+0xFA8 },
{ "hcIdx",2,0,12,nullptr },
{ "MonSound",21,0,20,(char*)table+0xFC8 },
{ "Mod1",2,0,16,nullptr },
{ "Mod2",2,0,17,nullptr },
{ "Mod3",2,0,18,nullptr },
{ "MinGrp",2,0,24,nullptr },
{ "MaxGrp",2,0,28,nullptr },
{ "AutoPos",4,0,32,nullptr },
{ "Stacks",4,0,33,nullptr },
{ "Replaceable",4,0,34,nullptr },
{ "Utrans",4,0,35,nullptr },
{ "Utrans(N)",4,0,36,nullptr },
{ "Utrans(H)",4,0,37,nullptr },
{ "TC",22,0,38,(char*)table+0xDA8 },
{ "TC Desecrated",22,0,40,(char*)table+0xDA8 },
{ "TC(N)",22,0,42,(char*)table+0xDA8 },
{ "TC(N) Desecrated",22,0,44,(char*)table+0xDA8 },
{ "TC(H)",22,0,46,(char*)table+0xDA8 },
{ "TC(H) Desecrated",22,0,48,(char*)table+0xDA8 },
{ "end",0,0,0,nullptr }
 };
 table->uniqueLink=((void*)CreateLinker());
 D2VectorStrc*target;
 {
  D2VectorStrc rows;Callback callback(g_000000014172A538,&rows);
  DATATBLS_CompileTxt(version,"SuperUniques","SuperUniques","SuperUniques",fields,52,&callback);
  D2VectorStrc result;sub_000000014024D750((Array_14024D750*)&result, (Array_14024D750*)&rows);FreeVector(&rows);
  target=&table->uniques;
  if(target!=&result){FreeVector(target);sub_000000014024D750((Array_14024D750*)target, (Array_14024D750*)&result);}
  if(!(result.nCapacity&0x8000000000000000)){auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,result.pData);}
 }
 if(table->uniques.nSize>=512)sub_00000001402BD020(target,512);
 for(int i=0;i<66;++i)table->ids[i]=0xFFFF;
 for(Size i=0;i<table->uniques.nSize;++i){
  ((Record*)target->pData)[i].nameCache=0x7FFF;
  const int id=((Record*)target->pData)[i].hc;
  if(id>=0&&id<66&&table->ids[id]==0xFFFF)table->ids[id]=(unsigned short)i;
 }
 for(int i=0;i<66;++i)D2_ASSERT(table->ids[i]!=0xFFFF);
}
