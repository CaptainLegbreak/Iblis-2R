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

struct Array_1402EF5D0;
void D2TxtRowVector_MoveFrom(Array_1402EF5D0* pThis, Array_1402EF5D0* pOther);   // 0x00000001402EF5D0

// Actual40B inline capacity with16B active functor; actual vector-before-vtable binding.
struct D2TxtRowCallback {
 struct Functor{void*vtable;D2TxtRowVector*rows;Functor(){}};
 union{Functor object;void* aInlineData[5];};
 __forceinline D2TxtRowCallback(void*v,D2TxtRowVector*r):object(){object.rows=r;object.vtable=v;}
};

extern void* gpRowFunctorVTable[];   // 0x000000014172F448

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable, D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback); // 0x00000001402492B0


// Complete ordinary primary HoradricCube.cpp36; current schema retained. These callback addresses
// have the positively source-identified input/output/parameter roles; no callable ABI/body asserted here.
extern char CubeInput; // 0x00000001402EE0E0
extern char CubeOutput; // 0x00000001402EE110
extern char CubeParam; // 0x00000001402EE140
void PropertyParser(unsigned char,const char*,void*,int); // 0x000000014025BE40
struct D2DataTables{char toClass[0x18];void*playerClass;char toCube[0x1590-0x20];D2TxtRowVector cube;};
struct D2DataTablesSlotStrc{D2DataTables*tables;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
__forceinline D2DataTables*GetTables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables;}
__forceinline void FreeVector(D2TxtRowVector*v){if(!(v->nCapacity&0x8000000000000000)){void*memory=v->pData;auto a=FOG_GetAllocator();a->pVtbl->pfFree(a,memory);v->pData=nullptr;}}
// 0x00000001402EE1D0
void DATATBLS_LoadCubeMainTxt(unsigned char version){
 auto tables=GetTables(version);
 D2BinFieldStrc fields[]={
 {"enabled",4,0,0,nullptr},
 {"firstLadderSeason",3,0,16,nullptr},
 {"lastLadderSeason",3,0,18,nullptr},
 {"min diff",4,0,1,nullptr},
 {"op",4,0,3,nullptr},
 {"param",2,0,4,&CubeParam},
 {"value",2,0,8,nullptr},
 {"class",13,0,2,&tables->playerClass},
 {"numinputs",4,0,12,nullptr},
 {"version",3,0,14,nullptr},
 {"input 1",26,0,0,&CubeInput},
 {"input 2",26,0,1,&CubeInput},
 {"input 3",26,0,2,&CubeInput},
 {"input 4",26,0,3,&CubeInput},
 {"input 5",26,0,4,&CubeInput},
 {"input 6",26,0,5,&CubeInput},
 {"input 7",26,0,6,&CubeInput},
 {"output",26,0,0,&CubeOutput},
 {"lvl",4,0,90,nullptr},
 {"plvl",4,0,91,nullptr},
 {"ilvl",4,0,92,nullptr},
 {"mod 1",28,0,105,(void*)PropertyParser},
 {"mod 1 chance",4,0,115,nullptr},
 {"mod 1 param",3,0,109,nullptr},
 {"mod 1 min",3,0,111,nullptr},
 {"mod 1 max",3,0,113,nullptr},
 {"mod 2",28,0,117,(void*)PropertyParser},
 {"mod 2 chance",4,0,127,nullptr},
 {"mod 2 param",3,0,121,nullptr},
 {"mod 2 min",3,0,123,nullptr},
 {"mod 2 max",3,0,125,nullptr},
 {"mod 3",28,0,129,(void*)PropertyParser},
 {"mod 3 chance",4,0,139,nullptr},
 {"mod 3 param",3,0,133,nullptr},
 {"mod 3 min",3,0,135,nullptr},
 {"mod 3 max",3,0,137,nullptr},
 {"mod 4",28,0,141,(void*)PropertyParser},
 {"mod 4 chance",4,0,151,nullptr},
 {"mod 4 param",3,0,145,nullptr},
 {"mod 4 min",3,0,147,nullptr},
 {"mod 4 max",3,0,149,nullptr},
 {"mod 5",28,0,153,(void*)PropertyParser},
 {"mod 5 chance",4,0,163,nullptr},
 {"mod 5 param",3,0,157,nullptr},
 {"mod 5 min",3,0,159,nullptr},
 {"mod 5 max",3,0,161,nullptr},
 {"output b",26,0,1,&CubeOutput},
 {"b lvl",4,0,179,nullptr},
 {"b plvl",4,0,180,nullptr},
 {"b ilvl",4,0,181,nullptr},
 {"b mod 1",28,0,194,(void*)PropertyParser},
 {"b mod 1 chance",4,0,204,nullptr},
 {"b mod 1 param",3,0,198,nullptr},
 {"b mod 1 min",3,0,200,nullptr},
 {"b mod 1 max",3,0,202,nullptr},
 {"b mod 2",28,0,206,(void*)PropertyParser},
 {"b mod 2 chance",4,0,216,nullptr},
 {"b mod 2 param",3,0,210,nullptr},
 {"b mod 2 min",3,0,212,nullptr},
 {"b mod 2 max",3,0,214,nullptr},
 {"b mod 3",28,0,218,(void*)PropertyParser},
 {"b mod 3 chance",4,0,228,nullptr},
 {"b mod 3 param",3,0,222,nullptr},
 {"b mod 3 min",3,0,224,nullptr},
 {"b mod 3 max",3,0,226,nullptr},
 {"b mod 4",28,0,230,(void*)PropertyParser},
 {"b mod 4 chance",4,0,240,nullptr},
 {"b mod 4 param",3,0,234,nullptr},
 {"b mod 4 min",3,0,236,nullptr},
 {"b mod 4 max",3,0,238,nullptr},
 {"b mod 5",28,0,242,(void*)PropertyParser},
 {"b mod 5 chance",4,0,252,nullptr},
 {"b mod 5 param",3,0,246,nullptr},
 {"b mod 5 min",3,0,248,nullptr},
 {"b mod 5 max",3,0,250,nullptr},
 {"output c",26,0,2,&CubeOutput},
 {"c lvl",4,0,268,nullptr},
 {"c plvl",4,0,269,nullptr},
 {"c ilvl",4,0,270,nullptr},
 {"c mod 1",28,0,283,(void*)PropertyParser},
 {"c mod 1 chance",4,0,293,nullptr},
 {"c mod 1 param",3,0,287,nullptr},
 {"c mod 1 min",3,0,289,nullptr},
 {"c mod 1 max",3,0,291,nullptr},
 {"c mod 2",28,0,295,(void*)PropertyParser},
 {"c mod 2 chance",4,0,305,nullptr},
 {"c mod 2 param",3,0,299,nullptr},
 {"c mod 2 min",3,0,301,nullptr},
 {"c mod 2 max",3,0,303,nullptr},
 {"c mod 3",28,0,307,(void*)PropertyParser},
 {"c mod 3 chance",4,0,317,nullptr},
 {"c mod 3 param",3,0,311,nullptr},
 {"c mod 3 min",3,0,313,nullptr},
 {"c mod 3 max",3,0,315,nullptr},
 {"c mod 4",28,0,319,(void*)PropertyParser},
 {"c mod 4 chance",4,0,329,nullptr},
 {"c mod 4 param",3,0,323,nullptr},
 {"c mod 4 min",3,0,325,nullptr},
 {"c mod 4 max",3,0,327,nullptr},
 {"c mod 5",28,0,331,(void*)PropertyParser},
 {"c mod 5 chance",4,0,341,nullptr},
 {"c mod 5 param",3,0,335,nullptr},
 {"c mod 5 min",3,0,337,nullptr},
 {"c mod 5 max",3,0,339,nullptr},
 {"end",0,0,0,nullptr},
 };
 // The modern complete caller contains no classic archive probes, only normal cube-data compilation.
 {
 D2TxtRowVector rows;D2TxtRowCallback callback(gpRowFunctorVTable,&rows);
 DATATBLS_CompileTxt(version,"cubemain","cubemain","cubemain",fields,344,&callback);
 D2TxtRowVector result;D2TxtRowVector_MoveFrom((Array_1402EF5D0*)&result, (Array_1402EF5D0*)&rows);FreeVector(&rows);
 auto target=&tables->cube;if(target!=&result){FreeVector(target);D2TxtRowVector_MoveFrom((Array_1402EF5D0*)target, (Array_1402EF5D0*)&result);}
 if(!(result.nCapacity&0x8000000000000000)){auto a=FOG_GetAllocator();a->pVtbl->pfFree(a,result.pData);}
 }
}
