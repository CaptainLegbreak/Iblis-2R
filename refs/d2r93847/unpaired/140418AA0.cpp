// 0x0000000140418AA0  Source/D2Game/Player/PlrMsgCheats.cpp
// D2R-only cheat helper: the skill id for a name. Looks the name up as a code in the skills' linker (+0x11C8,
// 0x140A121F0); when that fails, walks the skills and compares each skill's localised name (its skilldesc row's
// string, copied into 64 characters by 0x141227840) with the name, case-insensitive (0x1412277D0). -1 when none.
#include "D2Assert.h"

struct D2TxtLinkStrc;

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
    unsigned char pad0x000[0x23C];
    short wSkillDesc;                                // +0x23C
    unsigned char pad0x23E[0x2EC - 0x23E];
};

struct D2SkillDescTxt
{
    unsigned char pad0x000[0x8];
    unsigned short wStrName;                         // +0x08
    unsigned char pad0x00A[0x12C - 0xA];
};

template <typename T>
struct D2TxtVector
{
    T* pData;
    Size nSize;

    __forceinline const T& operator[](Size n) const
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
    unsigned char pad0x00[0x1190];
    D2TxtVector<D2SkillDescTxt> skillDesc;           // +0x1190
    char _unk0x11A0[0x10];
    D2TxtVector<D2SkillsTxt> skills;                 // +0x11B0
    char _unk0x11C0[0x8];
    D2TxtLinkStrc* pSkillsLinker;                    // +0x11C8
};

const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90
// iblis: differs its definition (0x140300A90, submitted) takes the data flag as unsigned char (it zero-extends cl); unsigned int makes callers zero-extend again (MATCHING_LESSONS)
int sub_0000000140A121F0(D2TxtLinkStrc* pLinker, const char* szCode, int nArg);   // 0x0000000140A121F0
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
// Call redirected by D2RLoader to D2RCore; original callee unknown.
const char* D2LANG_GetStringById_Unknown(unsigned short nStringId);
void sub_0000000141227840(char* szDest, unsigned long long nCount, const char* szSource);   // 0x0000000141227840
int sub_00000001412277D0(const char* szString1, const char* szString2);   // 0x00000001412277D0

template <typename T, typename U>
inline T NarrowCast(U nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<U>(nResult) == nValue && (nResult < T()) == (nValue < U()));
    return nResult;
}

__forceinline const D2SkillsTxt* DATATBLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill)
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

__forceinline const D2SkillDescTxt* DATATBLS_GetSkillDescTxtRecord(unsigned char nDataSet, short nDesc)
{
    const D2DataTablesStrc* dataTable = DATATBLS_GetDataTables(nDataSet);
    if (!(nDesc >= 0 && size_t(nDesc) < dataTable->skillDesc.size()))
    {
        if ([](...) -> bool
        {
#line 1092 "D2Common\\include\\D2Common\\CmnAccess.h"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: nDesc >= 0 && size_t(nDesc) < dataTable->skillDescTbl.size()" };
            return D2_ReportDetailedAssert(&site);
        }())
            __debugbreak();
    }

    if (nDesc >= 0 && size_t(nDesc) < dataTable->skillDesc.size())
        return &dataTable->skillDesc[size_t(nDesc)];

    return nullptr;
}

// 0x0000000140418AA0
int sub_0000000140418AA0(unsigned char nDataSet, const char* szName)
{
    const D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nDataSet);
    const int nSkillId = sub_0000000140A121F0(pDataTables->pSkillsLinker, szName, 0);
    if (nSkillId >= 0)
    {
        return nSkillId;
    }

    for (int nSkill = 0; nSkill < NarrowCast<int>(DATATBLS_GetDataTables(nDataSet)->skills.size()); ++nSkill)
    {
        const D2SkillsTxt* pSkillsTxt = DATATBLS_GetSkillsTxtRecord(nDataSet, nSkill);
        if (!pSkillsTxt || pSkillsTxt->wSkillDesc < 0 || size_t(pSkillsTxt->wSkillDesc) >= pDataTables->skillDesc.size())
        {
            continue;
        }

        const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nDataSet, nSkill);
        if (!pSkillsTxtRecord)
        {
            continue;
        }

        const D2SkillDescTxt* pSkillDescTxt = DATATBLS_GetSkillDescTxtRecord(nDataSet, pSkillsTxtRecord->wSkillDesc);
        if (!pSkillDescTxt)
        {
            continue;
        }

        char szSkillName[64];
        sub_0000000141227840(szSkillName, 64, D2LANG_GetStringById_Unknown(pSkillDescTxt->wStrName));
        if (!sub_00000001412277D0(szSkillName, szName))
        {
            return nSkill;
        }
    }

    return -1;
}
