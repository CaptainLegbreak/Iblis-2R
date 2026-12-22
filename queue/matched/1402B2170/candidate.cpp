#include "D2Assert.h"
// Full primary MonsterTbls1299 LoadUniqueNameTxt and supported generic row-loader template; three current name tables correspond to full supported master UniquePrefix/Suffix/Appellation controls.
using Size=unsigned long long;
struct D2BinFieldStrc{const char*name;int type,length;Size offset;void*link;};
struct D2VectorStrc{void*pData;Size nSize;Size nCapacity;__forceinline D2VectorStrc():pData(nullptr),nSize(0),nCapacity(0){}};
struct Callback {
 struct Functor{void* vtable;D2VectorStrc* rows;Functor(){}};
 union{Functor object;void* words[5];};
 // Actual40B inline capacity and vector-before-vtable constructor from supported2FB1D0.
 __forceinline Callback(void*v,D2VectorStrc*r):object(){object.rows=r;object.vtable=v;}
};
extern void* g_0000000141725DC0[]; // 0x0000000141725DC0
struct IAllocator_415AEB00;
struct AllocatorVTable{void*slots[4];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00{AllocatorVTable*pVtbl;};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
void DATATBLS_CompileTxt(unsigned char,const char*,const char*,const char*,D2BinFieldStrc*,Size,Callback*); // 0x00000001402492B0
// iblis: differs current typed32B schema/40B callback views, all seven actual CompileTxt slots.
struct Array_1400BCAF0;
void sub_00000001400BCAF0(Array_1400BCAF0* pThis, Array_1400BCAF0* pOther);   // 0x00000001400BCAF0
struct Tables{char beforeNames[0x1988];D2VectorStrc names[3];};
struct D2DataTablesSlotStrc{Tables*table;void*other;};extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
// iblis: differs actual16B dataset slots and current three24B word-vector fields at1988.
unsigned short sub_000000014023D9F0(const char*); // 0x000000014023D9F0
__forceinline void FreeVector(D2VectorStrc*v){if(!(v->nCapacity&0x8000000000000000)){void*memory=v->pData;auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,memory);v->pData=nullptr;}}
// 0x00000001402B2170
void sub_00000001402B2170(unsigned char version,const char*name,int index){
 D2_ASSERT(static_cast<unsigned char>(version-1)<=2);
 auto table=g_aDataTables[version].table;
 D2BinFieldStrc fields[]={{"Name",24,0,0,reinterpret_cast<void*>(sub_000000014023D9F0)},{"end",0,0,0,nullptr}};
 if(static_cast<unsigned>(index)<=2){
  D2VectorStrc rows;Callback callback(g_0000000141725DC0,&rows);
  DATATBLS_CompileTxt(version,name,name,name,fields,2,&callback);
  D2VectorStrc result;sub_00000001400BCAF0((Array_1400BCAF0*)&result, (Array_1400BCAF0*)&rows);FreeVector(&rows);
  auto target=&table->names[index];
  if(target!=&result){FreeVector(target);sub_00000001400BCAF0((Array_1400BCAF0*)target, (Array_1400BCAF0*)&result);}
  if(!(result.nCapacity&0x8000000000000000)){auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,result.pData);}
 }
}
