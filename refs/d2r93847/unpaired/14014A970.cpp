// 0x000000014014A970  Source/D2Client/Game/ControllerManager.cpp
// D2R-only (controller targeting): whether an id is set (not -1), not rejected by 0x1403377D0, and its entry in the
// manager's table (a blz::vector of 0x210-byte entries at +0x26E8, vector.h line 468 bounds assert) has +0x20 set.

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
bool sub_00000001403377D0(int nId);   // 0x00000001403377D0

struct ControllerEntry
{
    char _unk0x000[0x20];
    bool bActive;                                    // +0x20
    char _unk0x021[0x210 - 0x21];
};

struct ControllerEntryVector
{
    ControllerEntry* pData;                          // +0x00
    Size nSize;                                      // +0x08

    __forceinline ControllerEntry& operator[](Size n)
    {
        if (n >= nSize)
        {
            if ([&n, this](...) -> bool
            {
#line 468 "package_cache\\blz\\3.11.4\\include\\blz\\vector.h"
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
    ControllerEntryVector tEntries;                  // +0x26E8
};

// 0x000000014014A970
bool sub_000000014014A970(ControllerManager* pManager, int nId)
{
    if (nId == -1 || sub_00000001403377D0(nId))
    {
        return false;
    }

    ControllerEntryVector& tEntries = pManager->tEntries;
    if (tEntries[nId].bActive)
    {
        return true;
    }

    return false;
}
