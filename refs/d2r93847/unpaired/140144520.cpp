// 0x0000000140144520  Source/D2Client/Game/ControllerManager.cpp
// D2R-only (controller targeting): the controller manager's entry for a skill (a blz::vector of 0x210-byte entries
// at +0x26E8, vector.h line 459 bounds assert), verified to be a valid skill of the guessed game version's data
// tables (line 1246; its message gets the address of the skill type, as the image passes it); null when it is not.
#include "D2Assert.h"

using Size = unsigned long long;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const Size* pValue, const Size* pSize);   // 0x0000000140075BF0
bool D2_ReportAssertMessageArgs(D2DetailedAssertSite* pSite, const char* szFormat, ...);   // 0x000000014013F820
// iblis: differs a verification site carries the BC_VERIFY details: the detailed five-field record, not D2AssertSite

struct D2DataTablesStrc
{
    char _unk0x0000[0x11B8];
    unsigned long long nSkillRecords;                // +0x11B8
};

const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90
// iblis: differs its definition (0x140300A90, submitted) takes the data flag as unsigned char (it zero-extends cl); unsigned int makes callers zero-extend again (MATCHING_LESSONS)

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

struct ControllerSkillEntry
{
    char _unk0x000[0x210];
};

struct ControllerSkillVector
{
    ControllerSkillEntry* pData;                     // +0x00
    Size nSize;                                      // +0x08

    __forceinline const ControllerSkillEntry& operator[](Size n) const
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
};

struct ControllerManager
{
    char _unk0x0000[0x26E8];
    ControllerSkillVector tSkills;                   // +0x26E8

    const ControllerSkillEntry* GetSkillEntry(int skillType);
};

unsigned char sub_0000000140144A60(ControllerManager* pManager);   // 0x0000000140144A60

// 0x0000000140144520
const ControllerSkillEntry* ControllerManager::GetSkillEntry(int skillType)
{
    if (!(skillType >= 0 && skillType < NarrowCast<int>(DATATBLS_GetDataTables(sub_0000000140144A60(this))->nSkillRecords)))
    {
        if ([&](...) -> bool
        {
#line 1246 "D2Client\\src\\Game\\ControllerManager.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "\"Attempting to access skill data outside of the range of valid skilltypes %i\"", "Verification Failed", "BC_VERIFY: (skillType >= 0 && skillType < DataTablesGetNumSkills(GuessGameVersion()))" };
            return D2_ReportAssertMessageArgs(&site, "Attempting to access skill data outside of the range of valid skilltypes %i", &skillType);
        }())
            __debugbreak();
        return nullptr;
    }

    return &tSkills[skillType];
}
