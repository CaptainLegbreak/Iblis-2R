// Based on Iblis-Codex DATATBLS_LoadExperienceTxt (Source/D2Common/DATATBLS/DataTbls.cpp). D2R adds the Warlock column
// (8 classes: Amazon .. Warlock at +0x00 .. +0x1C, ExpRatio at +0x20, a 0x24-byte record) and compiles the txt through
// a row callback into a blz::vector that is moved into the data-table set. The data-table getter is the inline
// CmnAccess.h blz::array<.., 4> access of queue/matched/14030E610.
// The callback's functor is built by hand: the blz::function storage hands out 16 bytes, which take the functor's
// vtable (0x141CFAE60, written as a marked global: the tools cannot mark a compiler-made vtable) and the vector.
#include "D2Assert.h"

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

using Size = unsigned long long;
bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize);   // 0x0000000140075BF0

struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator*, void*);
};
struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};
DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

struct D2BinFieldStrc
{
    const char* szFieldName;
    Size nFieldType;
    Size nFieldOffset;
    void* pLinkField;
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

void D2TxtRowVector_MoveFrom(D2TxtRowVector* pThis, D2TxtRowVector* pOther);   // 0x00000001403098B0

struct D2TxtRowCallback
{
    union
    {
        unsigned char aInlineData[0x28];
        unsigned long long nTaggedObject;
    };
};

void* D2TxtRowCallback_Allocate(D2TxtRowCallback* pCallback, Size nSize, Size nAlign, bool bInline);   // 0x00000001402FE2F0
extern const void* const gpExperienceRowFunctorVTable[];   // 0x0000000141CFAE60

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable,
                         D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback);

struct D2DataTables
{
    unsigned char pad0x00[0x14E0];
    D2TxtRowVector experience;                       // +0x14E0
};

struct D2DataTablesSlot
{
    D2DataTables* pDataTables;
    void* pReserved;
};

struct D2DataTablesArray
{
    D2DataTablesSlot tSlots[4];

    __forceinline D2DataTablesSlot& operator[](Size n)
    {
        if (!(n < 4))
        {
            if ([&](...) -> bool
            {
#line 155 "package_cache\\blz\\3.11.4\\include\\blz\\array.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < N" };
                const Size nSize = 4;
                return D2_ReportSizeComparison(&site, &n, &nSize);
            }())
                __debugbreak();
        }
        return tSlots[n];
    }
};

extern D2DataTablesArray g_0000000142A9A580;   // 0x0000000142A9A580

// 0x000000014030B900
void DATATBLS_LoadExperienceTxt(unsigned char nDataSet)
{
    D2DataTables* pDataTables = g_0000000142A9A580[nDataSet].pDataTables;

    D2BinFieldStrc pTbl[] =
    {
        { "Amazon", 2, 0x00, nullptr },
        { "Sorceress", 2, 0x04, nullptr },
        { "Necromancer", 2, 0x08, nullptr },
        { "Paladin", 2, 0x0C, nullptr },
        { "Barbarian", 2, 0x10, nullptr },
        { "Druid", 2, 0x14, nullptr },
        { "Assassin", 2, 0x18, nullptr },
        { "Warlock", 2, 0x1C, nullptr },
        { "ExpRatio", 2, 0x20, nullptr },
        { "end", 0, 0, nullptr },
    };

    D2TxtRowVector tRows;
    D2TxtRowCallback tCallback;
    tCallback.nTaggedObject = 1;
    void** pFunctor = static_cast<void**>(D2TxtRowCallback_Allocate(&tCallback, 0x10, 8, true));
    pFunctor[1] = &tRows;
    pFunctor[0] = const_cast<void**>(gpExperienceRowFunctorVTable);
    DATATBLS_CompileTxt(nDataSet, "experience", "experience", "experience", pTbl, 0x24, &tCallback);

    D2TxtRowVector tResult;
    D2TxtRowVector_MoveFrom(&tResult, &tRows);
    if (!(tRows.nCapacity & 0x8000000000000000))
    {
        void* pMemory = tRows.pData;
        DamageAllocator* pAllocator = FOG_GetAllocator();
        pAllocator->pVTable->pfFree(pAllocator, pMemory);
        tRows.pData = nullptr;
    }

    D2TxtRowVector* pExperience = &pDataTables->experience;
    if (pExperience != &tResult)
    {
        if (pExperience->nCapacity >= 0)
        {
            void* pMemory = pExperience->pData;
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pMemory);
            pExperience->pData = nullptr;
        }
        D2TxtRowVector_MoveFrom(pExperience, &tResult);
    }

    if (!(tResult.nCapacity & 0x8000000000000000))
    {
        DamageAllocator* pAllocator = FOG_GetAllocator();
        pAllocator->pVTable->pfFree(pAllocator, tResult.pData);
    }
}
