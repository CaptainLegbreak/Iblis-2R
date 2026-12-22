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

struct Array_1402BDA20;
void D2TxtRowVector_MoveFrom(Array_1402BDA20* pThis, Array_1402BDA20* pOther);   // 0x00000001402BDA20

struct D2TxtRowCallback {
 struct Functor {void*vtable;D2TxtRowVector*rows;Functor(){}};
 union{Functor object;void*words[5];};
 // Proven active16B functor within40B callable, real rows-before-vtable construction boundary.
 __forceinline D2TxtRowCallback(void*v,D2TxtRowVector*r):object(){object.rows=r;object.vtable=v;}
};

extern void* gpRowFunctorVTable[];   // 0x000000014172A3A0

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable, D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback); // 0x00000001402492B0

struct D2DataTables{char prefix[0x1400];void*monLink;D2TxtRowVector tTable;};

struct D2DataTablesSlotStrc { D2DataTables* tables; void* other; };
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
__forceinline D2DataTables* DATATBLS_GetDataTables(unsigned char version) {
 D2_ASSERT(version >= 1 && version <= 3);
 return g_aDataTables[version].tables;
}
void sub_000000014025BE40(unsigned char version, const char* text, void* out, int row);   // 0x000000014025BE40

struct Table_00000001407D2ED0;
Table_00000001407D2ED0* sub_00000001407D2ED0();   // 0x00000001407D2ED0
// Complete primaryMonsterTbls2896 schema; currentproperty columns use the independently verified25BE40 callback (type28), not oldtype19 global linker.
// 0x00000001402B8C90
void sub_00000001402B8C90(unsigned char nDataSet)
{
    D2DataTables* pDataTables = DATATBLS_GetDataTables(nDataSet);
    D2BinFieldStrc pTbl[] =
    {
        { "Id", 18, 0, 0, &pDataTables->monLink },
        { "prop1", 28, 0, 4, reinterpret_cast<void*>(sub_000000014025BE40) },
        { "par1", 2, 0, 8, 0 },
        { "chance1", 4, 0, 292, 0 },
        { "min1", 2, 0, 12, 0 },
        { "max1", 2, 0, 16, 0 },
        { "prop2", 28, 0, 20, reinterpret_cast<void*>(sub_000000014025BE40) },
        { "chance2", 4, 0, 293, 0 },
        { "par2", 2, 0, 24, 0 },
        { "min2", 2, 0, 28, 0 },
        { "max2", 2, 0, 32, 0 },
        { "prop3", 28, 0, 36, reinterpret_cast<void*>(sub_000000014025BE40) },
        { "chance3", 4, 0, 294, 0 },
        { "par3", 2, 0, 40, 0 },
        { "min3", 2, 0, 44, 0 },
        { "max3", 2, 0, 48, 0 },
        { "prop4", 28, 0, 52, reinterpret_cast<void*>(sub_000000014025BE40) },
        { "chance4", 4, 0, 295, 0 },
        { "par4", 2, 0, 56, 0 },
        { "min4", 2, 0, 60, 0 },
        { "max4", 2, 0, 64, 0 },
        { "prop5", 28, 0, 68, reinterpret_cast<void*>(sub_000000014025BE40) },
        { "chance5", 4, 0, 296, 0 },
        { "par5", 2, 0, 72, 0 },
        { "min5", 2, 0, 76, 0 },
        { "max5", 2, 0, 80, 0 },
        { "prop6", 28, 0, 84, reinterpret_cast<void*>(sub_000000014025BE40) },
        { "chance6", 4, 0, 297, 0 },
        { "par6", 2, 0, 88, 0 },
        { "min6", 2, 0, 92, 0 },
        { "max6", 2, 0, 96, 0 },
        { "prop1 (N)", 28, 0, 100, reinterpret_cast<void*>(sub_000000014025BE40) },
        { "chance1 (N)", 4, 0, 298, 0 },
        { "par1 (N)", 2, 0, 104, 0 },
        { "min1 (N)", 2, 0, 108, 0 },
        { "max1 (N)", 2, 0, 112, 0 },
        { "prop2 (N)", 28, 0, 116, reinterpret_cast<void*>(sub_000000014025BE40) },
        { "chance2 (N)", 4, 0, 299, 0 },
        { "par2 (N)", 2, 0, 120, 0 },
        { "min2 (N)", 2, 0, 124, 0 },
        { "max2 (N)", 2, 0, 128, 0 },
        { "prop3 (N)", 28, 0, 132, reinterpret_cast<void*>(sub_000000014025BE40) },
        { "chance3 (N)", 4, 0, 300, 0 },
        { "par3 (N)", 2, 0, 136, 0 },
        { "min3 (N)", 2, 0, 140, 0 },
        { "max3 (N)", 2, 0, 144, 0 },
        { "prop4 (N)", 28, 0, 148, reinterpret_cast<void*>(sub_000000014025BE40) },
        { "chance4 (N)", 4, 0, 301, 0 },
        { "par4 (N)", 2, 0, 152, 0 },
        { "min4 (N)", 2, 0, 156, 0 },
        { "max4 (N)", 2, 0, 160, 0 },
        { "prop5 (N)", 28, 0, 164, reinterpret_cast<void*>(sub_000000014025BE40) },
        { "chance5 (N)", 4, 0, 302, 0 },
        { "par5 (N)", 2, 0, 168, 0 },
        { "min5 (N)", 2, 0, 172, 0 },
        { "max5 (N)", 2, 0, 176, 0 },
        { "prop6 (N)", 28, 0, 180, reinterpret_cast<void*>(sub_000000014025BE40) },
        { "chance6 (N)", 4, 0, 303, 0 },
        { "par6 (N)", 2, 0, 184, 0 },
        { "min6 (N)", 2, 0, 188, 0 },
        { "max6 (N)", 2, 0, 192, 0 },
        { "prop1 (H)", 28, 0, 196, reinterpret_cast<void*>(sub_000000014025BE40) },
        { "chance1 (H)", 4, 0, 304, 0 },
        { "par1 (H)", 2, 0, 200, 0 },
        { "min1 (H)", 2, 0, 204, 0 },
        { "max1 (H)", 2, 0, 208, 0 },
        { "prop2 (H)", 28, 0, 212, reinterpret_cast<void*>(sub_000000014025BE40) },
        { "chance2 (H)", 4, 0, 305, 0 },
        { "par2 (H)", 2, 0, 216, 0 },
        { "min2 (H)", 2, 0, 220, 0 },
        { "max2 (H)", 2, 0, 224, 0 },
        { "prop3 (H)", 28, 0, 228, reinterpret_cast<void*>(sub_000000014025BE40) },
        { "chance3 (H)", 4, 0, 306, 0 },
        { "par3 (H)", 2, 0, 232, 0 },
        { "min3 (H)", 2, 0, 236, 0 },
        { "max3 (H)", 2, 0, 240, 0 },
        { "prop4 (H)", 28, 0, 244, reinterpret_cast<void*>(sub_000000014025BE40) },
        { "chance4 (H)", 4, 0, 307, 0 },
        { "par4 (H)", 2, 0, 248, 0 },
        { "min4 (H)", 2, 0, 252, 0 },
        { "max4 (H)", 2, 0, 256, 0 },
        { "prop5 (H)", 28, 0, 260, reinterpret_cast<void*>(sub_000000014025BE40) },
        { "chance5 (H)", 4, 0, 308, 0 },
        { "par5 (H)", 2, 0, 264, 0 },
        { "min5 (H)", 2, 0, 268, 0 },
        { "max5 (H)", 2, 0, 272, 0 },
        { "prop6 (H)", 28, 0, 276, reinterpret_cast<void*>(sub_000000014025BE40) },
        { "chance6 (H)", 4, 0, 309, 0 },
        { "par6 (H)", 2, 0, 280, 0 },
        { "min6 (H)", 2, 0, 284, 0 },
        { "max6 (H)", 2, 0, 288, 0 },
        { "end", 0, 0, 0, 0 },
    };
    pDataTables->monLink=((void*)sub_00000001407D2ED0());

    {
        D2TxtRowVector tRows;
        D2TxtRowCallback tCallback(gpRowFunctorVTable, &tRows);
        DATATBLS_CompileTxt(nDataSet, "MonProp", "MonProp", "MonProp", pTbl, 0x138, &tCallback);

        D2TxtRowVector tResult;
        D2TxtRowVector_MoveFrom((Array_1402BDA20*)&tResult, (Array_1402BDA20*)&tRows);
        if (!(tRows.nCapacity & 0x8000000000000000))
        {
            void* pMemory = tRows.pData;
            IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
            pAllocator->pVtbl->pfFree(pAllocator, pMemory);
            tRows.pData = nullptr;
        }

        D2TxtRowVector* pTarget = &pDataTables->tTable;
        if (pTarget != &tResult)
        {
            if (pTarget->nCapacity >= 0)
            {
                void* pMemory = pTarget->pData;
                IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
                pAllocator->pVtbl->pfFree(pAllocator, pMemory);
                pTarget->pData = nullptr;
            }
            D2TxtRowVector_MoveFrom((Array_1402BDA20*)pTarget, (Array_1402BDA20*)&tResult);
        }

        if (!(tResult.nCapacity & 0x8000000000000000))
        {
            IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
            pAllocator->pVtbl->pfFree(pAllocator, tResult.pData);
        }
    }
}
