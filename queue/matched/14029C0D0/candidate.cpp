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

struct Array_140267480;
void D2TxtRowVector_MoveFrom(Array_140267480* pThis, Array_140267480* pOther);   // 0x0000000140267480

// Actual40B inline capacity with16B active functor; actual vector-before-vtable binding.
struct D2TxtRowCallback {
 struct Functor{void*vtable;D2TxtRowVector*rows;Functor(){}};
 union{Functor object;void* aInlineData[5];};
 __forceinline D2TxtRowCallback(void*v,D2TxtRowVector*r):object(){object.rows=r;object.vtable=v;}
};

extern void* gpRowFunctorVTable[];   // 0x0000000141728238

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable, D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback); // 0x00000001402492B0


struct D2DataTables{char before[0x1560];D2TxtRowVector groups;};
struct D2DataTablesSlotStrc{D2DataTables*tables;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
__forceinline D2DataTables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
__forceinline void FreeVector(D2TxtRowVector*v){if(!(v->nCapacity&0x8000000000000000)){void*memory=v->pData;auto a=FOG_GetAllocator();a->pVtbl->pfFree(a,memory);v->pData=nullptr;}}
// Full permitted primary ObjectsTbls_00640F20.cpp11, modern48B rows omit old Shrine/Well bytecolumns.
// 0x000000014029C0D0
void sub_000000014029C0D0(unsigned char version){
 auto tables=GetTables(version);
 D2BinFieldStrc fields[]={
 {"ID0",2,0,0,nullptr},
 {"DENSITY0",4,0,32,nullptr},
 {"PROB0",4,0,40,nullptr},
 {"ID1",2,0,4,nullptr},
 {"DENSITY1",4,0,33,nullptr},
 {"PROB1",4,0,41,nullptr},
 {"ID2",2,0,8,nullptr},
 {"DENSITY2",4,0,34,nullptr},
 {"PROB2",4,0,42,nullptr},
 {"ID3",2,0,12,nullptr},
 {"DENSITY3",4,0,35,nullptr},
 {"PROB3",4,0,43,nullptr},
 {"ID4",2,0,16,nullptr},
 {"DENSITY4",4,0,36,nullptr},
 {"PROB4",4,0,44,nullptr},
 {"ID5",2,0,20,nullptr},
 {"DENSITY5",4,0,37,nullptr},
 {"PROB5",4,0,45,nullptr},
 {"ID6",2,0,24,nullptr},
 {"DENSITY6",4,0,38,nullptr},
 {"PROB6",4,0,46,nullptr},
 {"ID7",2,0,28,nullptr},
 {"DENSITY7",4,0,39,nullptr},
 {"PROB7",4,0,47,nullptr},
 {"end",0,0,0,nullptr},
 };
 {
 D2TxtRowVector rows;D2TxtRowCallback callback(gpRowFunctorVTable,&rows);
 DATATBLS_CompileTxt(version,"objgroup","objgroup","objgroup",fields,48,&callback);
 D2TxtRowVector result;D2TxtRowVector_MoveFrom((Array_140267480*)&result, (Array_140267480*)&rows);FreeVector(&rows);
 auto target=&tables->groups;if(target!=&result){FreeVector(target);D2TxtRowVector_MoveFrom((Array_140267480*)target, (Array_140267480*)&result);}
 if(!(result.nCapacity&0x8000000000000000)){auto a=FOG_GetAllocator();a->pVtbl->pfFree(a,result.pData);}
 }
}
