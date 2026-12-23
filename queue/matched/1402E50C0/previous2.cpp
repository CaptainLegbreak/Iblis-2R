#include "D2Assert.h"
// Source OverlayTbls14; complete current schema retains the same ordinary overlay-data load flow.
// Modern name/Character/weapon-state/start-sound columns and224B record corroborated by this caller.
using Size=unsigned long long;
struct D2BinFieldStrc{const char*name;int type,length;Size offset;void*link;};
struct D2VectorStrc{void*pData;Size nSize;Size nCapacity;__forceinline D2VectorStrc():pData(nullptr),nSize(0),nCapacity(0){}};
struct Callback {
 struct Functor{void* vtable;D2VectorStrc* rows;Functor(){}};
 union{Functor object;void* words[5];};
 // Actual40B inline capacity and vector-before-vtable constructor from supported2FB1D0.
 __forceinline Callback(void*v,D2VectorStrc*r):object(){object.rows=r;object.vtable=v;}
};
extern void* g_000000014172EAF0[]; // 0x000000014172EAF0
struct IAllocator_415AEB00;
struct AllocatorVTable{void*slots[4];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00{AllocatorVTable*pVtbl;};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
void sub_00000001402492B0(unsigned char,const char*,const char*,const char*,D2BinFieldStrc*,Size,Callback*); // 0x00000001402492B0
// iblis: differs current typed32B schema/40B callback views, all seven actual CompileTxt slots.
struct Array_1402E57A0;
void sub_00000001402E57A0(Array_1402E57A0* pThis, Array_1402E57A0* pOther);   // 0x00000001402E57A0
struct Table_00000001407D2ED0;
Table_00000001407D2ED0* sub_00000001407D2ED0();   // 0x00000001407D2ED0
struct Tables{char gap[0x530];void*soundLink;char gap2[0x1258-0x538];void*overlayLink;D2VectorStrc overlays;};
struct D2DataTablesSlotStrc{Tables*table;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
// iblis: differs actual overlay/sound fields, identical16B dataset slots.
__forceinline void FreeVector(D2VectorStrc*v){if(!(v->nCapacity&0x8000000000000000)){void*memory=v->pData;auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,memory);v->pData=nullptr;}}
// 0x00000001402E50C0
void DATATBLS_LoadOverlayTxt(unsigned char version){
 D2_ASSERT(version>=1&&version<=3);
 auto table=g_aDataTables[version].table;
 D2BinFieldStrc fields[]={
 {"overlay",19,47,0,&table->overlayLink},{"Filename",1,64,50,nullptr},{"version",3,0,114,nullptr},
 {"Character",1,47,116,nullptr},{"PreDraw",4,0,164,nullptr},{"1ofN",2,0,168,nullptr},
 {"Xoffset",2,0,172,nullptr},{"Yoffset",2,0,176,nullptr},
 {"Height1",2,0,180,nullptr},{"Height2",2,0,184,nullptr},{"Height3",2,0,188,nullptr},{"Height4",2,0,192,nullptr},
 {"AnimRate",2,0,196,nullptr},{"LoopWaitTime",2,0,208,nullptr},{"Trans",4,0,212,nullptr},
 {"InitRadius",2,0,200,nullptr},{"Radius",2,0,204,nullptr},
 {"Red",4,0,213,nullptr},{"Green",4,0,214,nullptr},{"Blue",4,0,215,nullptr},
 {"NumDirections",4,0,216,nullptr},{"LocalBlood",4,0,217,nullptr},
 {"WeaponStateFlags",4,0,218,nullptr},{"WeaponStateGroup",4,0,219,nullptr},{"StartSound",22,0,220,&table->soundLink},
 {"end",0,0,0,nullptr}
 };
 table->overlayLink=((void*)sub_00000001407D2ED0());
 {
  D2VectorStrc rows;Callback callback(g_000000014172EAF0,&rows);
  sub_00000001402492B0(version,"Overlay","Overlay","Overlay",fields,224,&callback);
  D2VectorStrc result;sub_00000001402E57A0((Array_1402E57A0*)&result, (Array_1402E57A0*)&rows);FreeVector(&rows);
  auto target=&table->overlays;
  if(target!=&result){FreeVector(target);sub_00000001402E57A0((Array_1402E57A0*)target, (Array_1402E57A0*)&result);}
  if(!(result.nCapacity&0x8000000000000000)){auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,result.pData);}
 }
}
