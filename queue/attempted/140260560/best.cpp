extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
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
    const IAllocator_415AEB00VTable* pVTable;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140BB4BD0

struct D2BinFieldStrc
{
    const char* szFieldName;
    // non-original: adjacent type/length represented as their 64-bit packed value (all lengths zero here).
    volatile Size nTypeAndLength;
    // non-original: selected volatile schema stores preserve the observed scalar initialization.
    volatile Size nFieldOffset;
    void* volatile pLinkField;
};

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

void D2TxtRowVector_MoveFrom(D2TxtRowVector* pThis, D2TxtRowVector* pOther);   // 0x0000000140267C40

struct D2TxtRowCallback
{
    union
    {
        void* aInlineData[5];
        unsigned long long nTaggedObject;
    };
};

extern void* gpRowFunctorVTable[];   // 0x00000001417280E8

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable,
                         D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback); // 0x00000001402492B0

struct D2DataTables
{
    unsigned char pad0x0[0x1660];
    D2TxtRowVector tTable;   // +0x1660
};

struct D2DataTablesSlotStrc { D2DataTables* tables; void* other; };
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
__forceinline D2DataTables* DATATBLS_GetDataTables(unsigned char version) {
 D2_ASSERT(version >= 1 && version <= 3);
 return g_aDataTables[version].tables;
}
void sub_000000014025BE40(unsigned char version, const char* text, void* out, int row);   // 0x000000014025BE40

// 0x0000000140260560
void DATATBLS_LoadQualityItemsTxt(unsigned char nDataSet)
{
    D2DataTables* pDataTables = DATATBLS_GetDataTables(nDataSet);
    D2BinFieldStrc pTbl[19];
    // non-original: explicit initialization of the same schema fields; no additional accesses.
    pTbl[0].nTypeAndLength=28;
    pTbl[0].nFieldOffset=0x0C;
    pTbl[0].pLinkField=reinterpret_cast<void*>(sub_000000014025BE40);
    // non-original: boundary between scalar metadata initialization and the string-name assignment.
    _ReadWriteBarrier();
    pTbl[0].szFieldName="mod1code";
    pTbl[1].nTypeAndLength=28;
    pTbl[1].nFieldOffset=0x1C;
    pTbl[1].pLinkField=reinterpret_cast<void*>(sub_000000014025BE40);
    pTbl[1].szFieldName="mod2code";
    pTbl[2].nTypeAndLength=2;
    pTbl[2].nFieldOffset=0x10;
    pTbl[2].pLinkField=nullptr;
    pTbl[2].szFieldName="mod1param";
    pTbl[3].nTypeAndLength=2;
    pTbl[3].nFieldOffset=0x14;
    pTbl[3].pLinkField=nullptr;
    pTbl[3].szFieldName="mod1min";
    pTbl[4].nTypeAndLength=2;
    pTbl[4].nFieldOffset=0x18;
    pTbl[4].pLinkField=nullptr;
    pTbl[4].szFieldName="mod1max";
    pTbl[5].nTypeAndLength=2;
    pTbl[5].nFieldOffset=0x20;
    pTbl[5].pLinkField=nullptr;
    pTbl[5].szFieldName="mod2param";
    pTbl[6].nTypeAndLength=2;
    pTbl[6].nFieldOffset=0x24;
    pTbl[6].pLinkField=nullptr;
    pTbl[6].szFieldName="mod2min";
    pTbl[7].nTypeAndLength=2;
    pTbl[7].nFieldOffset=0x28;
    pTbl[7].pLinkField=nullptr;
    pTbl[7].szFieldName="mod2max";
    pTbl[8].nTypeAndLength=4;
    pTbl[8].nFieldOffset=0x00;
    pTbl[8].pLinkField=nullptr;
    pTbl[8].szFieldName="armor";
    pTbl[9].nTypeAndLength=4;
    pTbl[9].nFieldOffset=0x01;
    pTbl[9].pLinkField=nullptr;
    pTbl[9].szFieldName="weapon";
    pTbl[10].nTypeAndLength=4;
    pTbl[10].nFieldOffset=0x02;
    pTbl[10].pLinkField=nullptr;
    pTbl[10].szFieldName="shield";
    pTbl[11].nTypeAndLength=4;
    pTbl[11].nFieldOffset=0x03;
    pTbl[11].pLinkField=nullptr;
    pTbl[11].szFieldName="scepter";
    pTbl[12].nTypeAndLength=4;
    pTbl[12].nFieldOffset=0x04;
    pTbl[12].pLinkField=nullptr;
    pTbl[12].szFieldName="wand";
    pTbl[13].nTypeAndLength=4;
    pTbl[13].nFieldOffset=0x05;
    pTbl[13].pLinkField=nullptr;
    pTbl[13].szFieldName="staff";
    pTbl[14].nTypeAndLength=4;
    pTbl[14].nFieldOffset=0x06;
    pTbl[14].pLinkField=nullptr;
    pTbl[14].szFieldName="bow";
    pTbl[15].nTypeAndLength=4;
    pTbl[15].nFieldOffset=0x07;
    pTbl[15].pLinkField=nullptr;
    pTbl[15].szFieldName="boots";
    pTbl[16].nTypeAndLength=4;
    pTbl[16].nFieldOffset=0x08;
    pTbl[16].pLinkField=nullptr;
    pTbl[16].szFieldName="gloves";
    pTbl[17].nTypeAndLength=4;
    pTbl[17].nFieldOffset=0x09;
    pTbl[17].pLinkField=nullptr;
    pTbl[17].szFieldName="belt";
    pTbl[18].nTypeAndLength=0;
    pTbl[18].nFieldOffset=0x00;
    pTbl[18].pLinkField=nullptr;
    pTbl[18].szFieldName="end";

    {
        D2TxtRowVector tRows;
        D2TxtRowCallback tCallback;
        tCallback.nTaggedObject = 1;
        // non-original: fixed 16-byte functor uses the proven 40-byte blz::function inline-storage path.
        void** pFunctor = tCallback.aInlineData;
        pFunctor[1] = &tRows;
        pFunctor[0] = const_cast<void**>(gpRowFunctorVTable);
        DATATBLS_CompileTxt(nDataSet, "qualityitems", "qualityitems", "qualityitems", pTbl, 0x2C, &tCallback);

        D2TxtRowVector tResult;
        D2TxtRowVector_MoveFrom(&tResult, &tRows);
        if (!(tRows.nCapacity & 0x8000000000000000))
        {
            void* pMemory = tRows.pData;
            IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pMemory);
            tRows.pData = nullptr;
        }

        D2TxtRowVector* pTarget = &pDataTables->tTable;
        if (pTarget != &tResult)
        {
            if (pTarget->nCapacity >= 0)
            {
                void* pMemory = pTarget->pData;
                IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
                pAllocator->pVTable->pfFree(pAllocator, pMemory);
                pTarget->pData = nullptr;
            }
            D2TxtRowVector_MoveFrom(pTarget, &tResult);
        }

        if (!(tResult.nCapacity & 0x8000000000000000))
        {
            IAllocator_415AEB00* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, tResult.pData);
        }
    }
}
