// 0x000000014030BE50  DATATBLS_LoadDifficultyLevelsTxt
// Txt loader in the shape of the verified 0x1403193B0 / 0x14031B6F0: field table (read from the image), row
// callback functor built by hand, the compiled rows moved into the data tables.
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

using Size = unsigned long long;
extern "C" Size strlen(const char* szString);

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
    int nFieldType;
    int nFieldLength;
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

void D2TxtRowVector_MoveFrom(D2TxtRowVector* pThis, D2TxtRowVector* pOther);   // 0x0000000140309740

struct D2TxtRowCallback
{
    union
    {
        void* aInlineData[5];
        unsigned long long nTaggedObject;
    };
};

void* D2TxtRowCallback_Allocate(D2TxtRowCallback* pCallback, Size nSize, Size nAlign, bool bInline);   // 0x00000001402FE2F0
extern const void* const gpRowFunctorVTable[];   // 0x0000000141CFAEF0

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable,
                         D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback);

struct D2DataTables
{
    unsigned char pad0x0[0x14F8];
    D2TxtRowVector tTable;   // +0x14F8
};

D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90

void* sub_0000000140A11FA0(const char* szFile, int nLine);   // 0x0000000140A11FA0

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

// 0x000000014030BE50
void DATATBLS_LoadDifficultyLevelsTxt(unsigned char nDataSet)
{
    D2DataTables* pDataTables = g_0000000142A9A580[nDataSet].pDataTables;
    D2BinFieldStrc pTbl[] =
    {
        { "ResistPenalty", 2, 0, 0x00, nullptr },
        { "ResistPenaltyNonExpansion", 2, 0, 0x04, nullptr },
        { "DeathExpPenalty", 2, 0, 0x08, nullptr },
        { "LifeStealDivisor", 2, 0, 0x1C, nullptr },
        { "ManaStealDivisor", 2, 0, 0x20, nullptr },
        { "MonsterSkillBonus", 2, 0, 0x0C, nullptr },
        { "MonsterFreezeDivisor", 2, 0, 0x10, nullptr },
        { "MonsterColdDivisor", 2, 0, 0x14, nullptr },
        { "AiCurseDivisor", 2, 0, 0x18, nullptr },
        { "UniqueDamageBonus", 2, 0, 0x28, nullptr },
        { "ChampionDamageBonus", 2, 0, 0x24, nullptr },
        { "PlayerDamagePercentVSPlayer", 2, 0, 0x2C, nullptr },
        { "PlayerDamagePercentVSMercenary", 2, 0, 0x30, nullptr },
        { "PlayerDamagePercentVSPrimeEvil", 2, 0, 0x34, nullptr },
        { "PlayerHitReactBufferVSPlayer", 2, 0, 0x38, nullptr },
        { "PlayerHitReactBufferVSMonster", 2, 0, 0x3C, nullptr },
        { "MercenaryDamagePercentVSPlayer", 2, 0, 0x40, nullptr },
        { "MercenaryDamagePercentVSMercenary", 2, 0, 0x44, nullptr },
        { "MercenaryDamagePercentVSBoss", 2, 0, 0x48, nullptr },
        { "MercenaryMaxStunLength", 2, 0, 0x4C, nullptr },
        { "PrimeEvilDamagePercentVSPlayer", 2, 0, 0x50, nullptr },
        { "PrimeEvilDamagePercentVSMercenary", 2, 0, 0x54, nullptr },
        { "PrimeEvilDamagePercentVSPet", 2, 0, 0x58, nullptr },
        { "PetDamagePercentVSPlayer", 2, 0, 0x5C, nullptr },
        { "MonsterCEDamagePercent", 2, 0, 0x60, nullptr },
        { "MonsterFireEnchantExplosionDamagePercent", 2, 0, 0x64, nullptr },
        { "StaticFieldMin", 2, 0, 0x68, nullptr },
        { "GambleRare", 2, 0, 0x6C, nullptr },
        { "GambleSet", 2, 0, 0x70, nullptr },
        { "GambleUnique", 2, 0, 0x74, nullptr },
        { "GambleUber", 2, 0, 0x78, nullptr },
        { "GambleUltra", 2, 0, 0x7C, nullptr },
        { "ResistFloor", 2, 0, 0x80, nullptr },
        { "end", 0, 0, 0x00, nullptr },
    };

    {
        D2TxtRowVector tRows;
        D2TxtRowCallback tCallback;
        tCallback.nTaggedObject = 1;
        void** pFunctor = static_cast<void**>(D2TxtRowCallback_Allocate(&tCallback, 0x10, 8, true));
        pFunctor[1] = &tRows;
        pFunctor[0] = const_cast<void**>(gpRowFunctorVTable);
        DATATBLS_CompileTxt(nDataSet, "difficultylevels", "difficultylevels", "difficultylevels", pTbl, 0x84, &tCallback);

        D2TxtRowVector tResult;
        D2TxtRowVector_MoveFrom(&tResult, &tRows);
        if (!(tRows.nCapacity & 0x8000000000000000))
        {
            void* pMemory = tRows.pData;
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pMemory);
            tRows.pData = nullptr;
        }

        D2TxtRowVector* pTarget = &pDataTables->tTable;
        if (pTarget != &tResult)
        {
            if (pTarget->nCapacity >= 0)
            {
                void* pMemory = pTarget->pData;
                DamageAllocator* pAllocator = FOG_GetAllocator();
                pAllocator->pVTable->pfFree(pAllocator, pMemory);
                pTarget->pData = nullptr;
            }
            D2TxtRowVector_MoveFrom(pTarget, &tResult);
        }

        if (!(tResult.nCapacity & 0x8000000000000000))
        {
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, tResult.pData);
        }
    }
}
