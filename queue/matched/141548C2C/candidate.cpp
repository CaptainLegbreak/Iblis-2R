struct _RTL_CRITICAL_SECTION;

extern "C" __declspec(dllimport) int __stdcall InitializeCriticalSectionEx(_RTL_CRITICAL_SECTION* lpCriticalSection, unsigned long dwSpinCount, unsigned long Flags);

// 0x0000000141548C2C
int sub_0000000141548C2C(_RTL_CRITICAL_SECTION* pCriticalSection)
{
    return InitializeCriticalSectionEx(pCriticalSection, 4000, 0);
}
