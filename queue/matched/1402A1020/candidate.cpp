#include "D2Assert.h"
using Size = unsigned long long;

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

// Actual plain32B schema from supported93847 source, no qualifiers or packed kind model.
struct D2BinFieldStrc {const char*szFieldName;int nFieldType,nFieldLength;Size nFieldOffset;void*pLinkField;};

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

struct Array_1402A4770;
void sub_00000001402A4770(Array_1402A4770* pThis, Array_1402A4770* pOther);   // 0x00000001402A4770
static __forceinline void D2TxtRowVector_MoveFrom(D2TxtRowVector* pThis, D2TxtRowVector* pOther)
{
    sub_00000001402A4770(reinterpret_cast<Array_1402A4770*>(pThis), reinterpret_cast<Array_1402A4770*>(pOther));
}

struct D2TxtRowCallback {
 struct Functor {void*vtable;D2TxtRowVector*rows;Functor(){}};
 union{Functor object;void*words[5];};
 // Proven active16B functor within40B callable, real rows-before-vtable construction boundary.
 __forceinline D2TxtRowCallback(void*v,D2TxtRowVector*r):object(){object.rows=r;object.vtable=v;}
};

extern void* gpRowFunctorVTable[];   // 0x000000014172A178

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable, D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback); // 0x00000001402492B0

struct D2DataTables
{
    unsigned char pad0x0[0x14D8];
    D2TxtRowVector tLvlPrest;   // +0x14D8
};

struct D2DataTablesSlotStrc { D2DataTables* tables; void* other; };
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
__forceinline D2DataTables* DATATBLS_GetDataTables(unsigned char version) {
 D2_ASSERT(version >= 1 && version <= 3);
 return g_aDataTables[version].tables;
}
void sub_00000001402A0710(void* pUnused, char* szPath);   // 0x00000001402A0710

// Complete primary LvlTbls.cpp571, current23-field/428-byte data specialization.
// Independently identified in24AF70 master between CharTemplate and source-proven LvlWarp/Maze.
// 0x00000001402A1020
void sub_00000001402A1020(unsigned char nDataSet){
    D2BinFieldStrc pTbl[]={
        {"Def",2,0,0x0,nullptr},
        {"LevelId",2,0,0x4,nullptr},
        {"Populate",2,0,0x8,nullptr},
        {"Logicals",2,0,0xC,nullptr},
        {"Outdoors",2,0,0x10,nullptr},
        {"Animate",2,0,0x14,nullptr},
        {"KillEdge",2,0,0x18,nullptr},
        {"FillBlanks",2,0,0x1C,nullptr},
        {"SizeX",2,0,0x24,nullptr},
        {"SizeY",2,0,0x28,nullptr},
        {"AutoMap",2,0,0x2C,nullptr},
        {"Scan",2,0,0x30,nullptr},
        {"Pops",2,0,0x34,nullptr},
        {"PopPad",2,0,0x38,nullptr},
        {"Files",2,0,0x3C,nullptr},
        {"File1",1,59,0x40,nullptr},
        {"File2",1,59,0x7C,nullptr},
        {"File3",1,59,0xB8,nullptr},
        {"File4",1,59,0xF4,nullptr},
        {"File5",1,59,0x130,nullptr},
        {"File6",1,59,0x16C,nullptr},
        {"Dt1Mask",2,0,0x1A8,nullptr},
        {"end",0,0,0,nullptr},
    };
    auto pDataTables=DATATBLS_GetDataTables(nDataSet);
    {
        D2TxtRowVector tRows;
        D2TxtRowCallback tCallback(gpRowFunctorVTable, &tRows);
        DATATBLS_CompileTxt(nDataSet, "LvlPrest", "LvlPrest", "LvlPrest", pTbl, 0x1AC, &tCallback);

        D2TxtRowVector tResult;
        D2TxtRowVector_MoveFrom(&tResult, &tRows);
        if (!(tRows.nCapacity & 0x8000000000000000))
        {
            void* pMemory = tRows.pData;
            IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
            pAllocator->pVtbl->pfFree(pAllocator, pMemory);
            tRows.pData = nullptr;
        }

        D2TxtRowVector* pTarget = &pDataTables->tLvlPrest;
        if (pTarget != &tResult)
        {
            if (pTarget->nCapacity >= 0)
            {
                void* pMemory = pTarget->pData;
                IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
                pAllocator->pVtbl->pfFree(pAllocator, pMemory);
                pTarget->pData = nullptr;
            }
            D2TxtRowVector_MoveFrom(pTarget, &tResult);
        }

        if (!(tResult.nCapacity & 0x8000000000000000))
        {
            IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
            pAllocator->pVtbl->pfFree(pAllocator, tResult.pData);
        }
    }
    // Current428-byte records omit classic Expansion. Optional old preload is absent;
    // the actual game-data path-prefix pass remains for all six file names.
    auto records=static_cast<unsigned char*>(pDataTables->tLvlPrest.pData);
    for(Size i=0;i<pDataTables->tLvlPrest.nSize;++i){
        auto file=reinterpret_cast<char*>(records+i*428+64);
        for(Size j=0;j<6;++j){sub_00000001402A0710(nullptr, file);file+=60;}
    }
}
