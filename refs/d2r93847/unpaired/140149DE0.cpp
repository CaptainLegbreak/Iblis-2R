// 0x0000000140149DE0  Source/D2Client/Game/ControllerManager.cpp
// D2R-only (controller targeting): queues a quick cast: stores the value in one of the manager's two 20-byte cast
// entries (array.h line 155 bounds assert), stamps it with the game time (0x14008B300, +0x10) and lets 0x14014B920
// process the queue.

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

struct QuickCastEntry
{
    int nValue;                                      // +0x00
    int _unk04[3];                                   // +0x04
    int nTime;                                       // +0x10
};

struct QuickCastArray
{
    QuickCastEntry aEntries[2];

    __forceinline QuickCastEntry& operator[](Size n)
    {
        if (!(n < 2))
        {
            if ([&](...) -> bool
            {
#line 155 "package_cache\\blz\\3.11.4\\include\\blz\\array.h"
                static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n < N" };
                const Size nSize = 2;
                return D2_ReportSizeComparison(&site, &n, &nSize);
            }())
                __debugbreak();
        }
        return aEntries[n];
    }
};

struct ControllerManager
{
    QuickCastArray tQuickCasts;                      // +0x00
};

int sub_000000014008B300();   // 0x000000014008B300
void sub_000000014014B920(ControllerManager* pManager, int nArg);   // 0x000000014014B920

// 0x0000000140149DE0
void sub_0000000140149DE0(ControllerManager* pManager, int nArg, int nValue, int nIndex)
{
    pManager->tQuickCasts[nIndex].nValue = nValue;
    const int nTime = sub_000000014008B300();
    pManager->tQuickCasts[nIndex].nTime = nTime;
    sub_000000014014B920(pManager, nArg);
}
