#include "D2Assert.h"
// Fullprimary MonsterTbls2616 MonStats2 schema individually corroborated126currentnames; modern296Brow changes documented. Typed40Bcallback/32BField/24Bvector actualsupportedtemplate.
using Size=unsigned long long;
struct D2BinFieldStrc{const char*name;int type,length;Size offset;void*link;};
struct D2VectorStrc{void*pData;Size nSize;Size nCapacity;__forceinline D2VectorStrc():pData(nullptr),nSize(0),nCapacity(0){}};
struct Callback {
 struct Functor{void* vtable;D2VectorStrc* rows;Functor(){}};
 union{Functor object;void* words[5];};
 // Actual40B inline capacity and vector-before-vtable constructor from supported2FB1D0.
 __forceinline Callback(void*v,D2VectorStrc*r):object(){object.rows=r;object.vtable=v;}
};
extern void* g_000000014172A2C8[]; // 0x000000014172A2C8
struct IAllocator_415AEB00;
struct AllocatorVTable{void*slots[4];void(*Free)(IAllocator_415AEB00*,void*);};
struct IAllocator_415AEB00{AllocatorVTable*pVtbl;};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
void DATATBLS_CompileTxt(unsigned char,const char*,const char*,const char*,D2BinFieldStrc*,Size,Callback*); // 0x00000001402492B0
// iblis: differs current typed32B schema/40B callback views, all seven actual CompileTxt slots.
struct Array_1402BE000;
void sub_00000001402BE000(Array_1402BE000* pThis, Array_1402BE000* pOther);   // 0x00000001402BE000
struct Tables{char gap[0xFD0];D2VectorStrc monStats2;void*monStats2Link;};
struct D2DataTablesSlotStrc{Tables*table;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
// iblis: differs actual overlay/sound fields, identical16B dataset slots.
__forceinline void FreeVector(D2VectorStrc*v){if(!(v->nCapacity&0x8000000000000000)){void*memory=v->pData;auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,memory);v->pData=nullptr;}}
struct Table_00000001407D2ED0;
Table_00000001407D2ED0* sub_00000001407D2ED0();   // 0x00000001407D2ED0
// Address-only declaration of source-known MonStats2CompositLinker callback, primaryMonsterTbls2540; callback interface remains owned by actual CompileTxt, no direct ABI/body/clobber claim here.
void sub_00000001402B6B60(); // 0x00000001402B6B60
// 0x00000001402B6E70
void sub_00000001402B6E70(unsigned char version){
 // non-original: exactly the same1..3 dataset predicate in its observed unsigned-byte range representation.
 D2_ASSERT(static_cast<unsigned char>(version-1)<=2);
 auto table=g_aDataTables[version].table;
 D2BinFieldStrc fields[]={
{ "Id",17,0,0,&table->monStats2Link },
{ "Height",4,0,11,nullptr },
{ "overlayHeight",4,0,12,nullptr },
{ "pixHeight",4,0,13,nullptr },
{ "SizeX",4,0,8,nullptr },
{ "SizeY",4,0,9,nullptr },
{ "spawnCol",4,0,10,nullptr },
{ "MeleeRng",4,0,14,nullptr },
{ "BaseW",9,0,16,nullptr },
{ "HitClass",4,0,20,nullptr },
{ "HDv",26,0,0,(void*)sub_00000001402B6B60 },
{ "TRv",26,0,1,(void*)sub_00000001402B6B60 },
{ "LGv",26,0,2,(void*)sub_00000001402B6B60 },
{ "Rav",26,0,3,(void*)sub_00000001402B6B60 },
{ "Lav",26,0,4,(void*)sub_00000001402B6B60 },
{ "RHv",26,0,5,(void*)sub_00000001402B6B60 },
{ "LHv",26,0,6,(void*)sub_00000001402B6B60 },
{ "SHv",26,0,7,(void*)sub_00000001402B6B60 },
{ "S1v",26,0,8,(void*)sub_00000001402B6B60 },
{ "S2v",26,0,9,(void*)sub_00000001402B6B60 },
{ "S3v",26,0,10,(void*)sub_00000001402B6B60 },
{ "S4v",26,0,11,(void*)sub_00000001402B6B60 },
{ "S5v",26,0,12,(void*)sub_00000001402B6B60 },
{ "S6v",26,0,13,(void*)sub_00000001402B6B60 },
{ "S7v",26,0,14,(void*)sub_00000001402B6B60 },
{ "S8v",26,0,15,(void*)sub_00000001402B6B60 },
{ "HD",29,0,232,nullptr },
{ "TR",29,1,232,nullptr },
{ "LG",29,2,232,nullptr },
{ "RA",29,3,232,nullptr },
{ "LA",29,4,232,nullptr },
{ "RH",29,5,232,nullptr },
{ "LH",29,6,232,nullptr },
{ "SH",29,7,232,nullptr },
{ "S1",29,8,232,nullptr },
{ "S2",29,9,232,nullptr },
{ "S3",29,10,232,nullptr },
{ "S4",29,11,232,nullptr },
{ "S5",29,12,232,nullptr },
{ "S6",29,13,232,nullptr },
{ "S7",29,14,232,nullptr },
{ "S8",29,15,232,nullptr },
{ "TotalPieces",4,0,236,nullptr },
{ "mDT",29,0,240,nullptr },
{ "mNU",29,1,240,nullptr },
{ "mWL",29,2,240,nullptr },
{ "mGH",29,3,240,nullptr },
{ "mA1",29,4,240,nullptr },
{ "mA2",29,5,240,nullptr },
{ "mBL",29,6,240,nullptr },
{ "mSC",29,7,240,nullptr },
{ "mS1",29,8,240,nullptr },
{ "mS2",29,9,240,nullptr },
{ "mS3",29,10,240,nullptr },
{ "mS4",29,11,240,nullptr },
{ "mDD",29,12,240,nullptr },
{ "mKB",29,13,240,nullptr },
{ "mSQ",29,14,240,nullptr },
{ "mRN",29,15,240,nullptr },
{ "dDT",4,0,244,nullptr },
{ "dNU",4,0,245,nullptr },
{ "dWL",4,0,246,nullptr },
{ "dGH",4,0,247,nullptr },
{ "dA1",4,0,248,nullptr },
{ "dA2",4,0,249,nullptr },
{ "dBL",4,0,250,nullptr },
{ "dSC",4,0,251,nullptr },
{ "dS1",4,0,252,nullptr },
{ "dS2",4,0,253,nullptr },
{ "dS3",4,0,254,nullptr },
{ "dS4",4,0,255,nullptr },
{ "dDD",4,0,256,nullptr },
{ "dKB",4,0,257,nullptr },
{ "dSQ",4,0,258,nullptr },
{ "dRN",4,0,259,nullptr },
{ "A1mv",29,4,260,nullptr },
{ "A2mv",29,5,260,nullptr },
{ "SCmv",29,7,260,nullptr },
{ "S1mv",29,8,260,nullptr },
{ "S2mv",29,9,260,nullptr },
{ "S3mv",29,10,260,nullptr },
{ "S4mv",29,11,260,nullptr },
{ "noGfxHitTest",29,0,4,nullptr },
{ "htTop",3,0,270,nullptr },
{ "htLeft",3,0,272,nullptr },
{ "htWidth",3,0,274,nullptr },
{ "htHeight",3,0,276,nullptr },
{ "restore",4,0,293,nullptr },
{ "automapCel",2,0,280,nullptr },
{ "noMap",29,1,4,nullptr },
{ "noOvly",29,2,4,nullptr },
{ "isSel",29,3,4,nullptr },
{ "alSel",29,4,4,nullptr },
{ "noSel",29,5,4,nullptr },
{ "shiftSel",29,6,4,nullptr },
{ "corpseSel",29,7,4,nullptr },
{ "revive",29,8,4,nullptr },
{ "limitCorpses",29,21,4,nullptr },
{ "isAtt",29,9,4,nullptr },
{ "large",29,11,4,nullptr },
{ "small",29,10,4,nullptr },
{ "soft",29,12,4,nullptr },
{ "critter",29,13,4,nullptr },
{ "inert",29,17,4,nullptr },
{ "objCol",29,18,4,nullptr },
{ "deadCol",29,19,4,nullptr },
{ "unflatDead",29,20,4,nullptr },
{ "shadow",29,14,4,nullptr },
{ "noUniqueShift",29,15,4,nullptr },
{ "compositeDeath",29,16,4,nullptr },
{ "localBlood",4,0,284,nullptr },
{ "bleed",4,0,285,nullptr },
{ "light",4,0,286,nullptr },
{ "light-r",4,0,287,nullptr },
{ "light-g",4,0,288,nullptr },
{ "light-b",4,0,289,nullptr },
{ "Utrans",4,0,290,nullptr },
{ "Utrans(N)",4,0,291,nullptr },
{ "Utrans(H)",4,0,292,nullptr },
{ "InfernoLen",4,0,264,nullptr },
{ "InfernoAnim",4,0,265,nullptr },
{ "InfernoRollback",4,0,266,nullptr },
{ "ResurrectMode",13,0,267,(char*)table+0xB8 },
{ "ResurrectSkill",22,0,268,(char*)table+0x1200 },
{ "SpawnUniqueMod",22,0,294,(char*)table+0x1460 },
{ "end",0,0,0,nullptr }
 };
 table->monStats2Link=((void*)sub_00000001407D2ED0());
 {
  D2VectorStrc rows;Callback callback(g_000000014172A2C8,&rows);
  DATATBLS_CompileTxt(version,"monstats2","monstats2","monstats2",fields,296,&callback);
  D2VectorStrc result;sub_00000001402BE000((Array_1402BE000*)&result, (Array_1402BE000*)&rows);FreeVector(&rows);
  auto target=&table->monStats2;
  if(target!=&result){FreeVector(target);sub_00000001402BE000((Array_1402BE000*)target, (Array_1402BE000*)&result);}
  if(!(result.nCapacity&0x8000000000000000)){auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,result.pData);}
 }

}
