// 0x00000001404F9100  Source/D2Game/Player/PlrMsg.cpp
// iblis: std:c++17
// Adapted from Iblis-Codex PLRMSG_GetPotionManaPercent (1.14d): the percentage of mana the player will have when
// the running mana potion ends, for the client's globe. D2R reads the class record through the CmnAccess.h getter
// (a blz::vector), does the last step in 64 bits and narrows the result with an assert.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2StatListStrc;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

using Size = unsigned long long;
bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0
bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize);   // 0x0000000140075BF0

struct D2GameStrc
{
    char _unk0x00[0x170];
    int dwGameFrame;                                 // +0x170
};

struct D2CharStatsTxt
{
    char _unk0x00[0x36];
    unsigned char nManaRegen;                        // +0x36
    char _unk0x37[0x99];
};

struct D2CharStatsVector
{
    D2CharStatsTxt* pData;
    Size nSize;

    __forceinline D2CharStatsTxt& operator[](Size n)
    {
        if (n >= nSize)
        {
            if ([&n, this](...) -> bool
            {
#line 459 "package_cache\\blz\\3.11.4\\include\\blz\\vector.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < m_size" };
                return D2_ReportSizeComparison(&site, &n, &nSize);
            }())
                __debugbreak();
        }
        return pData[n];
    }

    Size size() const { return nSize; }
};

struct D2DataTables
{
    unsigned char pad0x00[0x1240];
    D2CharStatsVector plrDataTbl;                    // +0x1240
};

int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
int sub_00000001402F4E20(D2UnitStrc* pUnit);   // 0x00000001402F4E20
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
D2GameStrc* SUNIT_GetGameFromUnit(D2UnitStrc* pUnit);   // 0x000000014048FF00
int sub_00000001402F5800(D2StatListStrc* pStatList);   // 0x00000001402F5800
// iblis: differs this unit's calls need this shape (bytes equal with it; found by the C++ standard sweep)

__forceinline const D2CharStatsTxt* DATATBLS_GetCharStatsTxtRecord(unsigned char nDataFlag, int nClass)
{
    D2DataTables* dataTable = DATATBLS_GetDataTables(nDataFlag);
#line 1586 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(nClass >= 0 && size_t(nClass) < dataTable->plrDataTbl.size());
    if (nClass >= 0 && size_t(nClass) < dataTable->plrDataTbl.size())
        return &dataTable->plrDataTbl[size_t(nClass)];

    return nullptr;
}

template <typename T>
inline T NarrowCast(long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<long long>(nResult) == nValue && nValue >= 0);
    return nResult;
}

// 0x00000001404F9100
unsigned char PLRMSG_GetPotionManaPercent(D2UnitStrc* pUnit)
{
    const long long nMana = STATLIST_UnitGetStatValue(pUnit, 8, 0);
    const long long nMaxMana = sub_00000001402F4E20(pUnit);
    D2StatListStrc* pManaPotStatList = STATLIST_GetStatListFromUnitAndState(pUnit, 106);
    if (!pManaPotStatList || !static_cast<int>(nMaxMana))
    {
        return 0;
    }

#line 469 "D2Game\\src\\Player\\PlrMsg.cpp"
    const int nClassId = UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
    const D2CharStatsTxt* pCharStatsTxtRecord = DATATBLS_GetCharStatsTxtRecord(UNITS_GetDataSet(pUnit), nClassId);
    if (!pCharStatsTxtRecord)
    {
        return 0;
    }

    int nManaRegen = 25 * pCharStatsTxtRecord->nManaRegen;
    if (!nManaRegen)
    {
        nManaRegen = 7500;
    }

    const int nQuotient = static_cast<int>(nMaxMana) / nManaRegen;
    const int nRecoveryBonus = STATLIST_UnitGetStatValue(pUnit, 27, 0);
    const int nRecovery = STATLIST_UnitGetStatValue(pUnit, 26, 0);
    const int nManaMultiplier = nQuotient < 1 ? 1 : nQuotient;
    const int nFrameMultiplier = nManaMultiplier * (nRecoveryBonus + 100) / 100 + nRecovery;
    D2GameStrc* pGame = SUNIT_GetGameFromUnit(pUnit);
    const int nFrames = sub_00000001402F5800(pManaPotStatList) - pGame->dwGameFrame;
    long long nPotionManaPercent = 100 * (nMana + static_cast<long long>(nFrameMultiplier) * nFrames) / nMaxMana;
    if (nPotionManaPercent < 0)
    {
        nPotionManaPercent = 0;
    }
    else if (nPotionManaPercent > 100)
    {
        nPotionManaPercent = 100;
    }

    return NarrowCast<unsigned char>(nPotionManaPercent);
}
