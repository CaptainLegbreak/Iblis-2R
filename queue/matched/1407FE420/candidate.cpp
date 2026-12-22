// iblis: std:c++17
// Pins a thread to one logical processor. Where Windows has processor groups (the two functions looked up at run
// time), the processor is found group by group and the thread given that group's affinity; otherwise, or when that
// fails, the plain affinity mask is used. The processor is then made the thread's ideal one, and the caller yields
// so the thread can move.
#include <windows.h>

typedef DWORD (WINAPI* GetActiveProcessorCount_t)(WORD nGroup);
typedef BOOL (WINAPI* SetThreadGroupAffinity_t)(HANDLE hThread, const GROUP_AFFINITY* pAffinity,
                                                PGROUP_AFFINITY pPrevious);

extern GetActiveProcessorCount_t g_0000000141DEA0A0;   // 0x0000000141DEA0A0
static SetThreadGroupAffinity_t g_0000000141DEA088;    // 0x0000000141DEA088

// Gives the thread the affinity of the processor's group, where Windows has processor groups.
inline bool SetGroupAffinity(HANDLE hThread, unsigned int nProcessor, unsigned int& nIdeal)
{
    if (!g_0000000141DEA0A0)
        return false;
    GROUP_AFFINITY tAffinity = {};
    unsigned int nIndex = nProcessor;
    for (DWORD nCount = g_0000000141DEA0A0(tAffinity.Group); nIndex >= nCount;
         nCount = g_0000000141DEA0A0(++tAffinity.Group))
        nIndex -= nCount;
    tAffinity.Mask = 1ull << nIndex;
    BOOL bResult = g_0000000141DEA088(hThread, &tAffinity, nullptr);
    const bool bOk = bResult != 0;
    if (bResult)
        nIdeal = nIndex;
    else
        nIdeal = nProcessor;
    return bOk;
}

// 0x00000001407FE420
bool sub_00000001407FE420(HANDLE hThread, unsigned int nProcessor)
{
    unsigned int nIdeal = nProcessor;
    if (!SetGroupAffinity(hThread, nProcessor, nIdeal))
    {
        nIdeal = nProcessor;
        if (!SetThreadAffinityMask(hThread, 1ull << nProcessor))
            return false;
    }
    if (SetThreadIdealProcessor(hThread, nIdeal) == (DWORD)-1)
        return false;
    SwitchToThread();
    return true;
}
