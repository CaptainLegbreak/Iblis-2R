#include "D2Assert.h"
using Size = unsigned long long;
extern "C" Size strlen(const char* szString);

struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVtbl;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140BB4BD0

// Actual32B typed schema from complete supported modern loader source.
struct D2BinFieldStrc{const char*szFieldName;int nFieldType,nFieldLength;Size nFieldOffset;void*pLinkField;};

struct D2TxtRowVector
{
    void* pData;
    Size nSize;
    long long nCapacity;

    __forceinline D2TxtRowVector()
    {
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
    }
};

struct Array_1402A4360;
void D2TxtRowVector_MoveFrom(Array_1402A4360* pThis, Array_1402A4360* pOther);   // 0x00000001402A4360

// Actual40B inline capacity with16B active functor; actual vector-before-vtable binding.
struct D2TxtRowCallback {
 struct Functor{void*vtable;D2TxtRowVector*rows;Functor(){}};
 union{Functor object;void* aInlineData[5];};
 __forceinline D2TxtRowCallback(void*v,D2TxtRowVector*r):object(){object.rows=r;object.vtable=v;}
};

extern void* gpRowFunctorVTable[];   // 0x000000014172A130

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable, D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback); // 0x00000001402492B0


struct D2DataTables{char before[0x18C8];D2TxtRowVector warp;};
struct D2DataTablesSlotStrc{D2DataTables*tables;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
__forceinline D2DataTables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
__forceinline void FreeVector(D2TxtRowVector*v){if(!(v->nCapacity&0x8000000000000000)){void*memory=v->pData;auto a=FOG_GetAllocator();a->pVtbl->pfFree(a,memory);v->pData=nullptr;}}
// Full ordinary primary LvlTbls.cpp677 with actual modern16-field/96B row schema.
// 0x00000001402A1660
void sub_00000001402A1660(unsigned char version){
 D2BinFieldStrc fields[]={
 {"Name",1,39,0,nullptr},{"Id",2,0,44,nullptr},
 {"SelectX",2,0,48,nullptr},{"SelectY",2,0,52,nullptr},
 {"SelectDX",2,0,56,nullptr},{"SelectDY",2,0,60,nullptr},
 {"ExitWalkX",2,0,64,nullptr},{"ExitWalkY",2,0,68,nullptr},
 {"OffsetX",2,0,72,nullptr},{"OffsetY",2,0,76,nullptr},
 {"LitVersion",2,0,80,nullptr},{"Tiles",2,0,84,nullptr},
 {"NoInteract",2,0,88,nullptr},{"Direction",1,1,92,nullptr},
 {"UniqueId",2,0,40,nullptr},{"end",0,0,0,nullptr},
 };
 auto tables=GetTables(version);
 {
 D2TxtRowVector rows;D2TxtRowCallback callback(gpRowFunctorVTable,&rows);
 DATATBLS_CompileTxt(version,"LvlWarp","LvlWarp","LvlWarp",fields,96,&callback);
 D2TxtRowVector result;D2TxtRowVector_MoveFrom((Array_1402A4360*)&result, (Array_1402A4360*)&rows);FreeVector(&rows);
 auto target=&tables->warp;if(target!=&result){FreeVector(target);D2TxtRowVector_MoveFrom((Array_1402A4360*)target, (Array_1402A4360*)&result);}
 if(!(result.nCapacity&0x8000000000000000)){auto a=FOG_GetAllocator();a->pVtbl->pfFree(a,result.pData);}
 }
}
