// 0x0000000140097790  Source/D2Client/Unit/CUnit.cpp
// A skills.txt record for a data set: CmnAccess.h's checked getter, the same form as DATATBLS_GetCharStatsTxtRecord
// in queue/matched/14030E610 (the skill table is a blz::vector of 0x2EC-byte records at +0x11B0 of the table set).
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
bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0
bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize);   // 0x0000000140075BF0

struct D2SkillsTxt
{
    unsigned char pad0x000[0x2EC];
};

struct D2SkillsVector
{
    D2SkillsTxt* pData;
    Size nSize;

    __forceinline const D2SkillsTxt& operator[](Size n) const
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

struct D2DataTablesStrc
{
    unsigned char pad0x00[0x11B0];
    D2SkillsVector skills;                           // +0x11B0
};

const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
// iblis: differs its definition (0x140300A90, submitted) takes the data flag as unsigned char (it zero-extends cl); unsigned int makes callers zero-extend again (MATCHING_LESSONS)

// 0x0000000140097790
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill)
{
    const D2DataTablesStrc* dataTable = DATATBLS_GetDataTables(nDataSet);
    if (!(nSkill >= 0 && size_t(nSkill) < dataTable->skills.size()))
    {
        if ([](...) -> bool
        {
#line 1012 "D2Common\\include\\D2Common\\CmnAccess.h"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: nSkill >= 0 && size_t(nSkill) < dataTable->skillDataTbl.size()" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
    }

    if (nSkill >= 0 && size_t(nSkill) < dataTable->skills.size())
        return &dataTable->skills[size_t(nSkill)];

    return nullptr;
}
