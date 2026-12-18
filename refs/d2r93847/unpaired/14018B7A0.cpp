// 0x000000014018B7A0  Source/D2Client/Game/TargetingController.cpp
// D2R-only (controller targeting): whether any of the 16 controller slots holds a usable skill (0x14014A900) whose
// Skills.txt record (CmnAccess.h's checked getter, inlined; the local player's data set, or the client's) has flag
// bit 1 of +0x27. A member: the object in rcx is not used.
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
    unsigned char pad0x000[0x27];
    unsigned char nFlags27;                          // +0x27
    unsigned char pad0x028[0x2EC - 0x28];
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

struct D2UnitStrc;
struct ControllerManager;

struct D2ClientGlobalsStrc
{
    char _unk0x000[0x9CF];
    unsigned char nDataFlag;                           // +0x9CF
};

extern const unsigned int gdwBitMasks[32]; // 0x0000000141D996D0

int sub_0000000140117D20(int nSlot);   // 0x0000000140117D20
ControllerManager* sub_0000000140144640();   // 0x0000000140144640
bool sub_000000014014A900(ControllerManager* pManager, int nId);   // 0x000000014014A900
int sub_000000014008B2D0_GetLocalPlayerId();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480_GetPlayer(int nUnitId);   // 0x000000014009A480
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
D2ClientGlobalsStrc* sub_0000000140076010_GetClientGlobals();   // 0x0000000140076010

__forceinline const D2SkillsTxt* CMNACCESS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill)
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
    {
        const D2SkillsVector& skills = dataTable->skills;
        return &skills[nSkill];
    }

    return nullptr;
}

// 0x000000014018B7A0
bool sub_000000014018B7A0(void* pUnused)
{
    const unsigned char nDataFlag = sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId())
        ? UNITS_GetDataSet(sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId()))
        : sub_0000000140076010_GetClientGlobals()->nDataFlag;
    for (int nSlot = 0; nSlot < 16; ++nSlot)
    {
        const int nSkillId = sub_0000000140117D20(nSlot);
        ControllerManager* pManager = sub_0000000140144640();
        if (sub_000000014014A900(pManager, nSkillId))
        {
            const D2SkillsTxt* pSkillsTxtRecord = CMNACCESS_GetSkillsTxtRecord(nDataFlag, nSkillId);
            if (pSkillsTxtRecord && (pSkillsTxtRecord->nFlags27 & gdwBitMasks[1]))
            {
                return true;
            }
        }
    }

    return false;
}
