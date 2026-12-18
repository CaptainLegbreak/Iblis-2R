// D2R skill select panel (D2Client\src\UI\Widgets\SkillSelectPanel.cpp): the display state of one skill in the
// selection list. The checks follow Iblis-Codex's SPELLSEL_BuildSkillRows (1.14d 0x004AA3A0, spellsel.cpp);
// the inline data-table getters follow verified 0x140418AA0.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2SkillStrc;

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
bool sub_0000000140236EE0(D2DetailedAssertSite* pSite, const char* szMessage, D2SkillStrc* const* ppSkill);   // 0x0000000140236EE0

struct D2ClientGlobalsStrc
{
    char _unk0x000[0x9CF];
    unsigned char nDataFlag;                         // +0x9CF
};

struct D2SkillsTxt
{
    short nSkillId;                                  // +0x00
    char _unk0x02[0x22];
    unsigned char nFlags24;                          // +0x24
    unsigned char nFlags25;                          // +0x25
    unsigned char nFlags26;                          // +0x26
    unsigned char nFlags27;                          // +0x27
    unsigned char nFlags28;                          // +0x28
    unsigned char nFlags29;                          // +0x29
    char _unk0x2A[0x2];
    char nValue0x2C;                                 // +0x2C
    char _unk0x2D[0x23C - 0x2D];
    short wSkillDesc;                                // +0x23C
    unsigned char pad0x23E[0x2EC - 0x23E];
};

struct D2SkillDescTxt
{
    char _unk0x00[0x5];
    char nListRow;                                   // +0x05
    char _unk0x06[0x2];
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

struct D2DataTables
{
    unsigned char pad0x00[0x1190];
    D2TxtVector<D2SkillDescTxt> skillDesc;           // +0x1190
    char _unk0x11A0[0x10];
    D2TxtVector<D2SkillsTxt> skills;                 // +0x11B0
};

extern const unsigned int gdwBitMasks[32]; // 0x0000000141D996D0

D2ClientGlobalsStrc* sub_0000000140076010_GetClientGlobals();   // 0x0000000140076010
int sub_000000014008B2D0_GetLocalPlayerId();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480_GetPlayer(int nUnitId);   // 0x000000014009A480
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90
int SKILLS_GetQuantity(D2SkillStrc* ptSkill);   // 0x0000000140337FE0
int SKILLS_GetSkillInfo(const D2SkillStrc* pSkill, int* pOwnerGUID, int* pSkillId, int* pSkillLevel, int* pCharges);   // 0x000000014033CAA0
const D2SkillsTxt* SKILLS_GetSkillsTxtFromSkill(const D2SkillStrc* pSkill);   // 0x000000014033CBC0
int SKILLS_GetFlags(D2SkillStrc* pSkill);   // 0x000000014033CC00
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0

__forceinline const D2SkillsTxt* DATATBLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill)
{
    const D2DataTables* dataTable = DATATBLS_GetDataTables(nDataSet);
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
    const D2DataTables* dataTable = DATATBLS_GetDataTables(nDataSet);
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

__forceinline const D2SkillDescTxt* CLIENT_GetSkillDescTxtRecord(unsigned char nDataSet, int nSkillId)
{
    const D2SkillsTxt* pSkillsTxtRecord = DATATBLS_GetSkillsTxtRecord(nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
        return nullptr;

    return DATATBLS_GetSkillDescTxtRecord(nDataSet, pSkillsTxtRecord->wSkillDesc);
}

// 0x00000001414D8DF0
int SKILLSELECTPANEL_GetSkillState(D2SkillStrc* pSkill, bool bLeft, int nClass)
{
    const unsigned char nDataFlag = sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId())
        ? UNITS_GetDataSet(sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId()))
        : sub_0000000140076010_GetClientGlobals()->nDataFlag;

    if (!pSkill || (SKILLS_GetFlags(pSkill) & 8))
        return 7;

    const D2SkillsTxt* pSkillsTxt = SKILLS_GetSkillsTxtFromSkill(pSkill);
    if (!pSkillsTxt)
    {
        if ([&](...) -> bool {
#line 405 "D2Client\\src\\UI\\Widgets\\SkillSelectPanel.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__,
                "\"Skill has no associated data!\"", "Assertion Failed", "BC_ASSERT: false" };
            return sub_0000000140236EE0(&site, "Skill has no associated data!", &pSkill);
        }())
            __debugbreak();
        return 7;
    }

    const D2SkillDescTxt* pSkillDescTxt = CLIENT_GetSkillDescTxtRecord(nDataFlag, pSkillsTxt->nSkillId);
    if (!pSkillDescTxt)
    {
        if ([&](...) -> bool {
#line 411 "D2Client\\src\\UI\\Widgets\\SkillSelectPanel.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__,
                "\"Skill has no associated description!\"", "Assertion Failed", "BC_ASSERT: false" };
            return sub_0000000140236EE0(&site, "Skill has no associated description!", &pSkill);
        }())
            __debugbreak();
        return 7;
    }

    if (bLeft && !(pSkillsTxt->nFlags27 & gdwBitMasks[6]))
        return 7;

    if (pSkillsTxt->nFlags24 & gdwBitMasks[4])
        return 7;

    if (SKILLS_GetSkillInfo(pSkill, nullptr, nullptr, nullptr, nullptr))
        return 5;

    if (pSkillsTxt->nFlags28 & gdwBitMasks[4])
    {
        if (bLeft)
            return 7;

        if (SKILLS_GetQuantity(pSkill) > 0)
            return 4;

        return 7;
    }

    const char nListRow = pSkillDescTxt->nListRow;
    if (!nListRow)
        return 0;

    if (nListRow < 1 || nListRow > 3)
        return 7;

    if (pSkillsTxt->nValue0x2C != nClass)
        return 6;

    return 4 - nListRow;
}
