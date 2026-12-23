#include "D2Assert.h"
// Complete primary InvTbls schema and supported modern24B rowvector/40B callback; current inventory count30 asserted.
using Size=unsigned long long;
struct D2BinFieldStrc{const char*name;int type,length;Size offset;void*link;};
struct D2VectorStrc{void*pData;Size nSize;Size nCapacity;__forceinline D2VectorStrc():pData(nullptr),nSize(0),nCapacity(0){}};
struct Callback {
 struct Functor{void* vtable;D2VectorStrc* rows;Functor(){}};
 union{Functor object;void* words[5];};
 // Actual40B inline capacity and vector-before-vtable constructor from supported2FB1D0.
 __forceinline Callback(void*v,D2VectorStrc*r):object(){object.rows=r;object.vtable=v;}
};
extern void* g_000000014172E388[]; // 0x000000014172E388
struct IAllocator_415AEB00;
struct AllocatorVTable{void*slots[4];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00{AllocatorVTable*pVtbl;};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
void DATATBLS_CompileTxt(unsigned char,const char*,const char*,const char*,D2BinFieldStrc*,Size,Callback*); // 0x00000001402492B0
// iblis: differs current typed32B schema/40B callback views, all seven actual CompileTxt slots.
struct Array_1402E2F40;
void sub_00000001402E2F40(Array_1402E2F40* pThis, Array_1402E2F40* pOther);   // 0x00000001402E2F40
struct Tables{char gap[0x15a8];D2VectorStrc inventory;};
struct D2DataTablesSlotStrc{Tables*table;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
// iblis: differs actual overlay/sound fields, identical16B dataset slots.
__forceinline void FreeVector(D2VectorStrc*v){if(!(v->nCapacity&0x8000000000000000)){void*memory=v->pData;auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,memory);v->pData=nullptr;}}
// 0x00000001402E2000
void DATATBLS_LoadInventoryTxt(unsigned char version){
 D2BinFieldStrc fields[]={
{ "invLeft",2,0,0,nullptr },
{ "invRight",2,0,4,nullptr },
{ "invTop",2,0,8,nullptr },
{ "invBottom",2,0,12,nullptr },
{ "gridX",4,0,16,nullptr },
{ "gridY",4,0,17,nullptr },
{ "gridLeft",2,0,20,nullptr },
{ "gridRight",2,0,24,nullptr },
{ "gridTop",2,0,28,nullptr },
{ "gridBottom",2,0,32,nullptr },
{ "gridBoxWidth",4,0,36,nullptr },
{ "gridBoxHeight",4,0,37,nullptr },
{ "rArmLeft",2,0,40,nullptr },
{ "rArmRight",2,0,44,nullptr },
{ "rArmTop",2,0,48,nullptr },
{ "rArmBottom",2,0,52,nullptr },
{ "rArmWidth",4,0,56,nullptr },
{ "rArmHeight",4,0,57,nullptr },
{ "torsoLeft",2,0,60,nullptr },
{ "torsoRight",2,0,64,nullptr },
{ "torsoTop",2,0,68,nullptr },
{ "torsoBottom",2,0,72,nullptr },
{ "torsoWidth",4,0,76,nullptr },
{ "torsoHeight",4,0,77,nullptr },
{ "lArmLeft",2,0,80,nullptr },
{ "lArmRight",2,0,84,nullptr },
{ "lArmTop",2,0,88,nullptr },
{ "lArmBottom",2,0,92,nullptr },
{ "lArmWidth",4,0,96,nullptr },
{ "lArmHeight",4,0,97,nullptr },
{ "headLeft",2,0,100,nullptr },
{ "headRight",2,0,104,nullptr },
{ "headTop",2,0,108,nullptr },
{ "headBottom",2,0,112,nullptr },
{ "headWidth",4,0,116,nullptr },
{ "headHeight",4,0,117,nullptr },
{ "neckLeft",2,0,120,nullptr },
{ "neckRight",2,0,124,nullptr },
{ "neckTop",2,0,128,nullptr },
{ "neckBottom",2,0,132,nullptr },
{ "neckWidth",4,0,136,nullptr },
{ "neckHeight",4,0,137,nullptr },
{ "rHandLeft",2,0,140,nullptr },
{ "rHandRight",2,0,144,nullptr },
{ "rHandTop",2,0,148,nullptr },
{ "rHandBottom",2,0,152,nullptr },
{ "rHandWidth",4,0,156,nullptr },
{ "rHandHeight",4,0,157,nullptr },
{ "lHandLeft",2,0,160,nullptr },
{ "lHandRight",2,0,164,nullptr },
{ "lHandTop",2,0,168,nullptr },
{ "lHandBottom",2,0,172,nullptr },
{ "lHandWidth",4,0,176,nullptr },
{ "lHandHeight",4,0,177,nullptr },
{ "beltLeft",2,0,180,nullptr },
{ "beltRight",2,0,184,nullptr },
{ "beltTop",2,0,188,nullptr },
{ "beltBottom",2,0,192,nullptr },
{ "beltWidth",4,0,196,nullptr },
{ "beltHeight",4,0,197,nullptr },
{ "feetLeft",2,0,200,nullptr },
{ "feetRight",2,0,204,nullptr },
{ "feetTop",2,0,208,nullptr },
{ "feetBottom",2,0,212,nullptr },
{ "feetWidth",4,0,216,nullptr },
{ "feetHeight",4,0,217,nullptr },
{ "glovesLeft",2,0,220,nullptr },
{ "glovesRight",2,0,224,nullptr },
{ "glovesTop",2,0,228,nullptr },
{ "glovesBottom",2,0,232,nullptr },
{ "glovesWidth",4,0,236,nullptr },
{ "glovesHeight",4,0,237,nullptr },
{ "end",0,0,0,nullptr }
 };
 // non-original: same dataset1..3 unsigned-byte representation.
 D2_ASSERT(static_cast<unsigned char>(version-1)<=2);
 auto table=g_aDataTables[version].table;
 {
  D2VectorStrc rows;Callback callback(g_000000014172E388,&rows);
  DATATBLS_CompileTxt(version,"inventory","inventory","inventory",fields,240,&callback);
  D2VectorStrc result;sub_00000001402E2F40((Array_1402E2F40*)&result, (Array_1402E2F40*)&rows);FreeVector(&rows);
  auto target=&table->inventory;
  if(target!=&result){FreeVector(target);sub_00000001402E2F40((Array_1402E2F40*)target, (Array_1402E2F40*)&result);}
  if(!(result.nCapacity&0x8000000000000000)){auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,result.pData);}
 }
 D2_ASSERT(table->inventory.nSize==30);
}

