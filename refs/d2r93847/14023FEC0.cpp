// 0x000000014030C560  D2Common\src\DataTbls\DataTbls.cpp
// D2R's charstats.txt loader (1.14d: Iblis-Codex DATATBLS_LoadCharStatsTxt). The shape follows the verified loaders
// 0x14030B900 (experience) and 0x14031B6F0 (runes): the inline blz::array<.., 4> data-table access, a column table,
// the row callback's functor built by hand (vtable 0x141CFAE30, a marked global) and the blz::vector of 0xD0-byte
// records moved into the data tables (+0x1240). D2R adds the ten item slots' quality columns and StrClassOnly, and
// gives each class a display name: the string-table entry for its class code, or "<class>" when there is none.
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
extern "C" Size strlen(const char* szString);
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

void sub_0000000140309B90(D2TxtRowVector* pThis, D2TxtRowVector* pOther);   // 0x0000000140309B90

struct alignas(16) D2TxtRowCallback
{
    union
    {
        void* aInlineData[5];
        unsigned long long nTaggedObject;
    };
};

void* D2TxtRowCallback_Allocate(D2TxtRowCallback* pCallback, Size nSize, Size nAlign, bool bInline);   // 0x00000001402FE2F0
extern const void* const gpCharStatsRowFunctorVTable[];   // 0x0000000141CFAE30

void DATATBLS_CompileTxt(unsigned char nDataSet, const char* szName, const char* szFile, const char* szTable,
                         D2BinFieldStrc* pFields, Size nRecordSize, D2TxtRowCallback* pCallback);

int sub_0000000140308BE0(void* pLinker, char* szText, int* pValue, int nRow);   // 0x0000000140308BE0

struct D2CharStatsTxt
{
    char szName[0x10];                               // +0x00
    char _unk0x10[0x10];
    char szClass[0x10];                              // +0x20
    char _unk0x30[0xA0];
};

struct D2CharStatsRange
{
    D2CharStatsTxt* pData;
    Size nSize;

    __forceinline D2CharStatsTxt* begin() { return pData; }
    __forceinline D2CharStatsTxt* end() { return pData + nSize; }
};

struct D2DataTables
{
    unsigned char pad0x0000[0x38];
    void* pBodyLocsLinker;                           // +0x38
    unsigned char pad0x0040[0x1188];
    void* pLinker11C8;                             // +0x11C8
    unsigned char pad0x11D0[0x70];
    D2TxtRowVector charstats;                        // +0x1240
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

static __forceinline Size StringLength(const char* szString)
{
    Size nLength;
    if (*szString != 0)
    {
        nLength = strlen(szString);
    }
    else
    {
        nLength = 0;
    }
    return nLength;
}

struct D2StringView
{
    const char* pData;
    Size nLength;

    __forceinline D2StringView()
    {
    }

    __forceinline D2StringView& operator=(const char* szString)
    {
        pData = szString;
        nLength = StringLength(szString);
        return *this;
    }
};

const char* sub_000000014030D527_Unknown(D2StringView* pString);
void sub_0000000141227840(char* szDest, int nCount, const char* szSource);   // 0x0000000141227840
// iblis: differs the same copy with a char source here (0x14030D543, 0x14030D557, 0x14030D5A0)
void sub_00000001412276A0(char* szDest, int nCount, const char* szSource);   // 0x00000001412276A0

// 0x000000014030C560
void DATATBLS_LoadCharStatsTxt(unsigned char nDataSet)
{
    D2DataTables* pDataTables = g_0000000142A9A580[nDataSet].pDataTables;

    D2BinFieldStrc pTbl[] =
    {
        { "class", 1, 15, 0x20, nullptr },
        { "str", 4, 0, 0x30, nullptr },
        { "dex", 4, 0, 0x31, nullptr },
        { "vit", 4, 0, 0x33, nullptr },
        { "int", 4, 0, 0x32, nullptr },
        { "stamina", 4, 0, 0x34, nullptr },
        { "hpadd", 4, 0, 0x35, nullptr },
        { "ManaRegen", 4, 0, 0x36, nullptr },
        { "ToHitFactor", 2, 0, 0x38, nullptr },
        { "WalkVelocity", 4, 0, 0x3C, nullptr },
        { "RunVelocity", 4, 0, 0x3D, nullptr },
        { "RunDrain", 4, 0, 0x3E, nullptr },
        { "LifePerLevel", 4, 0, 0x3F, nullptr },
        { "StaminaPerLevel", 4, 0, 0x40, nullptr },
        { "ManaPerLevel", 4, 0, 0x41, nullptr },
        { "LifePerVitality", 4, 0, 0x42, nullptr },
        { "StaminaPerVitality", 4, 0, 0x43, nullptr },
        { "ManaPerMagic", 4, 0, 0x44, nullptr },
        { "BlockFactor", 4, 0, 0x45, nullptr },
        { "basewclass", 9, 0, 0x48, nullptr },
        { "MinimumCastingDelay", 2, 0, 0x50, nullptr },
        { "StrAllSkills", 24, 0, 0x54, reinterpret_cast<void*>(sub_0000000140308BE0) },
        { "StrSkillTab1", 24, 0, 0x56, reinterpret_cast<void*>(sub_0000000140308BE0) },
        { "StrSkillTab2", 24, 0, 0x58, reinterpret_cast<void*>(sub_0000000140308BE0) },
        { "StrSkillTab3", 24, 0, 0x5A, reinterpret_cast<void*>(sub_0000000140308BE0) },
        { "StrClassOnly", 24, 0, 0x5C, reinterpret_cast<void*>(sub_0000000140308BE0) },
        { "StartSkill", 22, 0, 0xB0, &pDataTables->pLinker11C8 },
        { "Skill 1", 22, 0, 0xB2, &pDataTables->pLinker11C8 },
        { "Skill 2", 22, 0, 0xB4, &pDataTables->pLinker11C8 },
        { "Skill 3", 22, 0, 0xB6, &pDataTables->pLinker11C8 },
        { "Skill 4", 22, 0, 0xB8, &pDataTables->pLinker11C8 },
        { "Skill 5", 22, 0, 0xBA, &pDataTables->pLinker11C8 },
        { "Skill 6", 22, 0, 0xBC, &pDataTables->pLinker11C8 },
        { "Skill 7", 22, 0, 0xBE, &pDataTables->pLinker11C8 },
        { "Skill 8", 22, 0, 0xC0, &pDataTables->pLinker11C8 },
        { "Skill 9", 22, 0, 0xC2, &pDataTables->pLinker11C8 },
        { "Skill 10", 22, 0, 0xC4, &pDataTables->pLinker11C8 },
        { "StatPerLevel", 4, 0, 0x4C, nullptr },
        { "SkillsPerLevel", 4, 0, 0x4D, nullptr },
        { "LightRadius", 3, 0, 0x4E, nullptr },
        { "HealthPotionPercent", 2, 0, 0xC8, nullptr },
        { "ManaPotionPercent", 2, 0, 0xCC, nullptr },
        { "item1loc", 13, 0, 0x64, &pDataTables->pBodyLocsLinker },
        { "item2loc", 13, 0, 0x6C, &pDataTables->pBodyLocsLinker },
        { "item3loc", 13, 0, 0x74, &pDataTables->pBodyLocsLinker },
        { "item4loc", 13, 0, 0x7C, &pDataTables->pBodyLocsLinker },
        { "item5loc", 13, 0, 0x84, &pDataTables->pBodyLocsLinker },
        { "item6loc", 13, 0, 0x8C, &pDataTables->pBodyLocsLinker },
        { "item7loc", 13, 0, 0x94, &pDataTables->pBodyLocsLinker },
        { "item8loc", 13, 0, 0x9C, &pDataTables->pBodyLocsLinker },
        { "item9loc", 13, 0, 0xA4, &pDataTables->pBodyLocsLinker },
        { "item10loc", 13, 0, 0xAC, &pDataTables->pBodyLocsLinker },
        { "item1", 9, 0, 0x60, nullptr },
        { "item1count", 4, 0, 0x65, nullptr },
        { "item1quality", 4, 0, 0x66, nullptr },
        { "item2", 9, 0, 0x68, nullptr },
        { "item2count", 4, 0, 0x6D, nullptr },
        { "item2quality", 4, 0, 0x6E, nullptr },
        { "item3", 9, 0, 0x70, nullptr },
        { "item3count", 4, 0, 0x75, nullptr },
        { "item3quality", 4, 0, 0x76, nullptr },
        { "item4", 9, 0, 0x78, nullptr },
        { "item4count", 4, 0, 0x7D, nullptr },
        { "item4quality", 4, 0, 0x7E, nullptr },
        { "item5", 9, 0, 0x80, nullptr },
        { "item5count", 4, 0, 0x85, nullptr },
        { "item5quality", 4, 0, 0x86, nullptr },
        { "item6", 9, 0, 0x88, nullptr },
        { "item6count", 4, 0, 0x8D, nullptr },
        { "item6quality", 4, 0, 0x8E, nullptr },
        { "item7", 9, 0, 0x90, nullptr },
        { "item7count", 4, 0, 0x95, nullptr },
        { "item7quality", 4, 0, 0x96, nullptr },
        { "item8", 9, 0, 0x98, nullptr },
        { "item8count", 4, 0, 0x9D, nullptr },
        { "item8quality", 4, 0, 0x9E, nullptr },
        { "item9", 9, 0, 0xA0, nullptr },
        { "item9count", 4, 0, 0xA5, nullptr },
        { "item9quality", 4, 0, 0xA6, nullptr },
        { "item10", 9, 0, 0xA8, nullptr },
        { "item10count", 4, 0, 0xAD, nullptr },
        { "item10quality", 4, 0, 0xAE, nullptr },
        { "end", 0, 0, 0x00, nullptr },
    };

    D2TxtRowVector tRows;
    D2TxtRowCallback tCallback;
    tCallback.nTaggedObject = 1;
    void** pFunctor = static_cast<void**>(D2TxtRowCallback_Allocate(&tCallback, 0x10, 8, true));
    pFunctor[1] = &tRows;
    pFunctor[0] = const_cast<void**>(gpCharStatsRowFunctorVTable);
    DATATBLS_CompileTxt(nDataSet, "charstats", "charstats", "charstats", pTbl, 0xD0, &tCallback);

    D2TxtRowVector tResult;
    sub_0000000140309B90(&tResult, &tRows);
    if (!(tRows.nCapacity & 0x8000000000000000))
    {
        void* pMemory = tRows.pData;
        DamageAllocator* pAllocator = FOG_GetAllocator();
        pAllocator->pVTable->pfFree(pAllocator, pMemory);
        tRows.pData = nullptr;
    }

    D2TxtRowVector* pCharStats = &pDataTables->charstats;
    if (pCharStats != &tResult)
    {
        if (pCharStats->nCapacity >= 0)
        {
            void* pMemory = pCharStats->pData;
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pMemory);
            pCharStats->pData = nullptr;
        }
        sub_0000000140309B90(pCharStats, &tResult);
    }

    if (!(tResult.nCapacity & 0x8000000000000000))
    {
        DamageAllocator* pAllocator = FOG_GetAllocator();
        pAllocator->pVTable->pfFree(pAllocator, tResult.pData);
    }

    Size nCount = pDataTables->charstats.nSize;
    D2CharStatsTxt* pRecord = (D2CharStatsTxt*)pCharStats->pData;
    char szOpen[0x10] = "<";
    char szClose[0x10] = ">";
    D2StringView tClass;
    // The original walks the class codes and the records side by side, and ends each name through the class pointer
    // (record +0x0F is 0x11 before the class code at +0x20): this loop is the form that compiles to those bytes.
    if (nCount)
    {
        const char* szClass = pRecord->szClass;
        do
        {
            tClass = szClass;
            const char* szName = sub_000000014030D527_Unknown(&tClass);
            if (!szName)
            {
                char szBuffer[0x200];
                char szCode[0x200];
                sub_0000000141227840(szBuffer, 0x200, szOpen);
                sub_0000000141227840(szCode, 0xF, szClass);
                sub_00000001412276A0(szBuffer, 0x200, szCode);
                sub_00000001412276A0(szBuffer, 0x200, szClose);
                sub_0000000141227840(pRecord->szName, 0x10, szBuffer);
            }
            else
            {
                sub_0000000141227840(pRecord->szName, 0x10, szName);
            }
    
            const_cast<char*>(szClass)[-0x11] = 0;
            szClass += sizeof(D2CharStatsTxt);
            ++pRecord;
        } while (--nCount);
    }
}
