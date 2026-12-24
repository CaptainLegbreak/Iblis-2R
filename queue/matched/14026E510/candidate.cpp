#include "D2Assert.h"
// Complete primary MonsterTbls2415 MonSounds schema: full40columns/148B rows plus actual typed40Bcallback and24B vector lifetimes. Parent3A11C0 mapping independentlycorroborated whole schema/calls.
using Size=unsigned long long;
struct D2BinFieldStrc{const char*name;int type,length;Size offset;void*link;};
struct D2VectorStrc{void*pData;Size nSize;Size nCapacity;__forceinline D2VectorStrc():pData(nullptr),nSize(0),nCapacity(0){}};
struct Callback {
 struct Functor{void* vtable;D2VectorStrc* rows;Functor(){}};
 union{Functor object;void* words[5];};
 // Actual40B inline capacity and vector-before-vtable constructor from supported2FB1D0.
 __forceinline Callback(void*v,D2VectorStrc*r):object(){object.rows=r;object.vtable=v;}
};
extern void* g_00000001416400D0[]; // 0x00000001416400D0
struct IAllocator_415AEB00;
struct AllocatorVTable{void*slots[4];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00{AllocatorVTable*pVtbl;};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
void DATATBLS_CompileTxt(unsigned char,const char*,const char*,const char*,D2BinFieldStrc*,Size,Callback*); // 0x0000000140203F60
// iblis: differs current typed32B schema/40B callback views, all seven actual CompileTxt slots.
struct Array_1402764D0;
void sub_00000001402764D0(Array_1402764D0* pThis, Array_1402764D0* pOther);   // 0x00000001402764D0
struct Tables{char gap[0xF78];D2VectorStrc sounds;void*soundsLink;};
struct D2DataTablesSlotStrc{Tables*table;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
__forceinline void FreeVector(D2VectorStrc*v){if(!(v->nCapacity&0x8000000000000000)){void*memory=v->pData;auto a=sub_0000000140B3AC60();a->pVtbl->Free(a,memory);v->pData=nullptr;}}
struct Table_0000000140761F90;
Table_0000000140761F90* sub_0000000140761F90();   // 0x0000000140761F90
// 0x000000014026E510
void sub_000000014026E510(unsigned char version){
 // non-original: exactly the same1..3 dataset predicate in its observed unsigned-byte range representation.
 D2_ASSERT(static_cast<unsigned char>(version-1)<=2);
 auto table=g_aDataTables[version].table;
 D2BinFieldStrc fields[]={
{ "Id",17,0,0,&table->soundsLink },
{ "Attack1",21,0,4,(char*)table+0x4F8 },
{ "Att1Del",2,0,8,nullptr },
{ "Att1Prb",2,0,12,nullptr },
{ "Attack2",21,0,28,(char*)table+0x4F8 },
{ "Att2Del",2,0,32,nullptr },
{ "Att2Prb",2,0,36,nullptr },
{ "Weapon1",21,0,16,(char*)table+0x4F8 },
{ "Wea1Del",2,0,20,nullptr },
{ "Wea1Vol",2,0,24,nullptr },
{ "Weapon2",21,0,40,(char*)table+0x4F8 },
{ "Wea2Del",2,0,44,nullptr },
{ "Wea2Vol",2,0,48,nullptr },
{ "HitSound",21,0,52,(char*)table+0x4F8 },
{ "HitDelay",2,0,56,nullptr },
{ "DeathSound",21,0,60,(char*)table+0x4F8 },
{ "DeaDelay",2,0,64,nullptr },
{ "Skill1",21,0,68,(char*)table+0x4F8 },
{ "Skill2",21,0,72,(char*)table+0x4F8 },
{ "Skill3",21,0,76,(char*)table+0x4F8 },
{ "Skill4",21,0,80,(char*)table+0x4F8 },
{ "Footstep",21,0,84,(char*)table+0x4F8 },
{ "FootstepLayer",21,0,88,(char*)table+0x4F8 },
{ "FsCnt",2,0,92,nullptr },
{ "FsOff",2,0,96,nullptr },
{ "FsPrb",2,0,100,nullptr },
{ "Neutral",21,0,104,(char*)table+0x4F8 },
{ "NeuTime",2,0,108,nullptr },
{ "Init",21,0,112,(char*)table+0x4F8 },
{ "Taunt",21,0,116,(char*)table+0x4F8 },
{ "Flee",21,0,120,(char*)table+0x4F8 },
{ "CvtMo1",13,0,124,(char*)table+0xB8 },
{ "CvtMo2",13,0,132,(char*)table+0xB8 },
{ "CvtMo3",13,0,140,(char*)table+0xB8 },
{ "CvtSk1",21,0,128,(char*)table+0x11C8 },
{ "CvtSk2",21,0,136,(char*)table+0x11C8 },
{ "CvtSk3",21,0,144,(char*)table+0x11C8 },
{ "CvtTgt1",13,0,125,(char*)table+0xB8 },
{ "CvtTgt2",13,0,133,(char*)table+0xB8 },
{ "CvtTgt3",13,0,141,(char*)table+0xB8 },
{ "end",0,0,0,nullptr }
 };
 table->soundsLink=((void*)sub_0000000140761F90());
 {
  D2VectorStrc rows;Callback callback(g_00000001416400D0,&rows);
  DATATBLS_CompileTxt(version,"monsounds","monsounds","monsounds",fields,148,&callback);
  D2VectorStrc result;sub_00000001402764D0((Array_1402764D0*)&result, (Array_1402764D0*)&rows);FreeVector(&rows);
  auto target=&table->sounds;
  if(target!=&result){FreeVector(target);sub_00000001402764D0((Array_1402764D0*)target, (Array_1402764D0*)&result);}
  if(!(result.nCapacity&0x8000000000000000)){auto a=sub_0000000140B3AC60();a->pVtbl->Free(a,result.pData);}
 }

}
