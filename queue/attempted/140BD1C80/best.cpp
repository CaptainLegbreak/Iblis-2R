extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

int SRegLoadValue(const char* szKeyName, const char* szValueName, unsigned int dwFlags, unsigned int* pValue);   // 0x0000000140BD4180

extern unsigned int g_0000000142093778;          // 0x0000000142093778
extern _RTL_SRWLOCK g_0000000142093780;   // 0x0000000142093780
extern void* g_0000000142093788;          // 0x0000000142093788
extern int g_0000000142093790;            // 0x0000000142093790
extern unsigned int g_0000000141F2E79C;          // 0x0000000141F2E79C
void sub_00000001415BE6A0();                     // 0x00000001415BE6A0

// Returns the crash-dump lock, setting up the dump state on first use (lock, cleared fields, the "No Minidumps"
// setting).
// 0x0000000140BD1C80
_RTL_SRWLOCK* sub_0000000140BD1C80()
{
    if (!(g_0000000142093778 & 1))
    {
        g_0000000142093778 |= 1;
        InitializeSRWLock(&g_0000000142093780);
        g_0000000142093788 = 0;
        g_0000000142093790 = 0;
        // the callee reads neither its first nor its third argument and the image sets neither: the values passed here aren't
        // known (one that isn't 0 gives the image's order of the two stores)
        SRegLoadValue(0, "No Minidumps", 1, &g_0000000141F2E79C);
        atexit(sub_00000001415BE6A0);
    }
    return &g_0000000142093780;
}
