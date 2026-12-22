#include "D2Assert.h"
// Complete primary DataTbls.cpp DATATBLS_LoadSomeTxts, with current ordinary act-code, player-class name, and moncalc tables.
// Actual typed schema32/row-vector24/inline-callback40 from supported 93847 LoadShortTxt and LoadCodeTxt templates.
using Size=unsigned long long;
struct Record{char name[32];unsigned token;};
struct D2BinFieldStrc{const char*name;int type,length;Size offset;void*link;};
struct D2VectorStrc{Record*pData;Size nSize;Size nCapacity;__forceinline D2VectorStrc():pData(nullptr),nSize(0),nCapacity(0){}};
struct Callback{struct Functor{void*vtable;D2VectorStrc*rows;Functor(){}};union{Functor object;void*words[5];};__forceinline Callback(void*v,D2VectorStrc*r):object(){object.rows=r;object.vtable=v;}};
struct IAllocator_415AEB00;struct AllocatorVTable{void*slots[4];void(*Free)(IAllocator_415AEB00*,void*);};struct IAllocator_415AEB00{AllocatorVTable*pVtbl;};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
void DATATBLS_CompileTxt(unsigned char,const char*,const char*,const char*,D2BinFieldStrc*,Size,Callback*); // 0x00000001402492B0
// iblis: differs current concrete schema/callback views, all seven actual slots retained.
// noalias (non-original): the link had the bodies of the callees marked so and knew what they leave alone.
__declspec(noalias) void sub_000000014024C480(D2VectorStrc*,D2VectorStrc*); // 0x000000014024C480
// iblis: differs the proved 36-byte token specialization uses the common 24-byte vector prefix.
struct Array{Record*data;Size size;Size capacity:63;Size notOwned:1;};
void sub_00000001402D6220(Array*,Size); // 0x00000001402D6220
extern void* g_000000014172D960[]; // 0x000000014172D960
__forceinline void FreeVector(D2VectorStrc*v){if(!(v->nCapacity&0x8000000000000000)){void*memory=v->pData;auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,memory);}}
struct Rows:D2VectorStrc{
 __forceinline Rows(){}
 __forceinline Rows(Rows&&other){sub_000000014024C480(this,&other);}
 // non-original: snapshot the actual allocation before the ownership test; the same buffer is freed exactly once.
 __forceinline ~Rows(){auto memory=pData;if(!(nCapacity&0x8000000000000000)){auto a=sub_0000000140BB4BD0();a->pVtbl->Free(a,memory);}}
};
__forceinline Rows Load(unsigned char version,const char*name,const char*file,D2BinFieldStrc*fields){
 D2VectorStrc rows;{Callback callback(g_000000014172D960,&rows);
 DATATBLS_CompileTxt(version,name,file,file,fields,36,&callback);}
 Rows result;sub_000000014024C480(&result,&rows);FreeVector(&rows);return result;
}
extern "C" void* memcpy(void*,const void*,Size);
// Actual current token rows are 36 bytes; classic D2TokRecord's direction tail belongs only to MonMode.
struct Tables{char omitted[6736];Array merged;Record*type;Record*mode;};
struct D2DataTablesSlotStrc{Tables*table;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
// 0x00000001402D5DB0
void sub_00000001402D5DB0(unsigned char version){
 D2_ASSERT(static_cast<unsigned char>(version-1)<=2);
 auto table=g_aDataTables[version].table;
 D2BinFieldStrc fields[]={{"name",1,31,0,nullptr},{"token",9,0,32,nullptr},{"end",0,0,0,nullptr}};
 auto type=Load(version,"objects","objecttokens",fields);
 auto mode=Load(version,"ObjMode","ObjMode",fields);
 auto typeCount=type.nSize;
 sub_00000001402D6220(&table->merged,typeCount+mode.nSize);
 auto out=table->merged.data;auto typeData=type.pData;table->type=out;
 memcpy(out,typeData,typeCount*sizeof(Record));
 out = out + (typeCount);auto modeData=mode.pData;table->mode=out;
 memcpy(out,modeData,mode.nSize*sizeof(Record));
}
