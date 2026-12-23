#include "D2Assert.h"
// Complete Codex BeltTbls primary schema plus current four default-item column pairs; actual supported row-vector/callback template.
using Size=unsigned long long;
struct D2BinFieldStrc{const char*name;int type,length;Size offset;void*link;};
struct D2VectorStrc{void*pData;Size nSize;Size nCapacity;__forceinline D2VectorStrc():pData(nullptr),nSize(0),nCapacity(0){}};
struct Callback {
 struct Functor{void* vtable;D2VectorStrc* rows;Functor(){}};
 union{Functor object;void* words[5];};
 // Actual40B inline capacity and vector-before-vtable constructor from supported2FB1D0.
 __forceinline Callback(void*v,D2VectorStrc*r):object(){object.rows=r;object.vtable=v;}
};
extern void* g_000000014172DF30[]; // 0x000000014172DF30
struct IAllocator_415AEB00;
struct AllocatorVTable{void*slots[4];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00{AllocatorVTable*pVtbl;};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
void DATATBLS_CompileTxt(unsigned char,const char*,const char*,const char*,D2BinFieldStrc*,Size,Callback*); // 0x00000001402492B0
// iblis: differs current typed32B schema/40B callback views, all seven actual CompileTxt slots.
struct Array_1402E1C60;
void sub_00000001402E1C60(Array_1402E1C60* pThis, Array_1402E1C60* pOther);   // 0x00000001402E1C60
struct Tables{char gap[0x1578];D2VectorStrc belts;};
struct D2DataTablesSlotStrc{Tables*table;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
// iblis: differs actual overlay/sound fields, identical16B dataset slots.
__forceinline void FreeVector(D2VectorStrc*v){if(!(v->nCapacity&0x8000000000000000)){void*memory=v->pData;auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,memory);v->pData=nullptr;}}
// 0x00000001402E0C30
void DATATBLS_LoadBeltsTxt(unsigned char version){
 // non-original: exactly the same1..3 dataset predicate in its observed unsigned-byte range representation.
 D2_ASSERT(static_cast<unsigned char>(version-1)<=2);
 auto table=g_aDataTables[version].table;
 D2BinFieldStrc fields[]={
{ "numboxes",4,0,4,nullptr },
{ "box1left",2,0,8,nullptr },
{ "box1right",2,0,12,nullptr },
{ "box1top",2,0,16,nullptr },
{ "box1bottom",2,0,20,nullptr },
{ "box2left",2,0,24,nullptr },
{ "box2right",2,0,28,nullptr },
{ "box2top",2,0,32,nullptr },
{ "box2bottom",2,0,36,nullptr },
{ "box3left",2,0,40,nullptr },
{ "box3right",2,0,44,nullptr },
{ "box3top",2,0,48,nullptr },
{ "box3bottom",2,0,52,nullptr },
{ "box4left",2,0,56,nullptr },
{ "box4right",2,0,60,nullptr },
{ "box4top",2,0,64,nullptr },
{ "box4bottom",2,0,68,nullptr },
{ "box5left",2,0,72,nullptr },
{ "box5right",2,0,76,nullptr },
{ "box5top",2,0,80,nullptr },
{ "box5bottom",2,0,84,nullptr },
{ "box6left",2,0,88,nullptr },
{ "box6right",2,0,92,nullptr },
{ "box6top",2,0,96,nullptr },
{ "box6bottom",2,0,100,nullptr },
{ "box7left",2,0,104,nullptr },
{ "box7right",2,0,108,nullptr },
{ "box7top",2,0,112,nullptr },
{ "box7bottom",2,0,116,nullptr },
{ "box8left",2,0,120,nullptr },
{ "box8right",2,0,124,nullptr },
{ "box8top",2,0,128,nullptr },
{ "box8bottom",2,0,132,nullptr },
{ "box9left",2,0,136,nullptr },
{ "box9right",2,0,140,nullptr },
{ "box9top",2,0,144,nullptr },
{ "box9bottom",2,0,148,nullptr },
{ "box10left",2,0,152,nullptr },
{ "box10right",2,0,156,nullptr },
{ "box10top",2,0,160,nullptr },
{ "box10bottom",2,0,164,nullptr },
{ "box11left",2,0,168,nullptr },
{ "box11right",2,0,172,nullptr },
{ "box11top",2,0,176,nullptr },
{ "box11bottom",2,0,180,nullptr },
{ "box12left",2,0,184,nullptr },
{ "box12right",2,0,188,nullptr },
{ "box12top",2,0,192,nullptr },
{ "box12bottom",2,0,196,nullptr },
{ "box13left",2,0,200,nullptr },
{ "box13right",2,0,204,nullptr },
{ "box13top",2,0,208,nullptr },
{ "box13bottom",2,0,212,nullptr },
{ "box14left",2,0,216,nullptr },
{ "box14right",2,0,220,nullptr },
{ "box14top",2,0,224,nullptr },
{ "box14bottom",2,0,228,nullptr },
{ "box15left",2,0,232,nullptr },
{ "box15right",2,0,236,nullptr },
{ "box15top",2,0,240,nullptr },
{ "box15bottom",2,0,244,nullptr },
{ "box16left",2,0,248,nullptr },
{ "box16right",2,0,252,nullptr },
{ "box16top",2,0,256,nullptr },
{ "box16bottom",2,0,260,nullptr },
{ "defaultItemTypeCol1",15,0,280,(char*)table+0x1360 },
{ "defaultItemCodeCol1",9,0,264,(char*)table+0x258 },
{ "defaultItemTypeCol2",15,0,282,(char*)table+0x1360 },
{ "defaultItemCodeCol2",9,0,268,(char*)table+0x258 },
{ "defaultItemTypeCol3",15,0,284,(char*)table+0x1360 },
{ "defaultItemCodeCol3",9,0,272,(char*)table+0x258 },
{ "defaultItemTypeCol4",15,0,286,(char*)table+0x1360 },
{ "defaultItemCodeCol4",9,0,276,(char*)table+0x258 },
{ "end",0,0,0,nullptr }
 };
 {
  D2VectorStrc rows;Callback callback(g_000000014172DF30,&rows);
  DATATBLS_CompileTxt(version,"belts","belts","belts",fields,288,&callback);
  D2VectorStrc result;sub_00000001402E1C60((Array_1402E1C60*)&result, (Array_1402E1C60*)&rows);FreeVector(&rows);
  auto target=&table->belts;
  if(target!=&result){FreeVector(target);sub_00000001402E1C60((Array_1402E1C60*)target, (Array_1402E1C60*)&result);}
  if(!(result.nCapacity&0x8000000000000000)){auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,result.pData);}
 }
 D2_ASSERT(table->belts.nSize/2==7);
}
