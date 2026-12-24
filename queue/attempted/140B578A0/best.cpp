extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

int SRegLoadValue(const char* szKeyName, const char* szValueName, unsigned int dwFlags, unsigned int* pValue);   // 0x0000000140B59590

extern unsigned int g_0000000141FA40B0;          // 0x0000000141FA40B0
extern _RTL_SRWLOCK g_0000000141FA40B8;   // 0x0000000141FA40B8
extern void* g_0000000141FA40C0;          // 0x0000000141FA40C0
extern int g_0000000141FA40C8;            // 0x0000000141FA40C8
extern unsigned int g_0000000141E3F52C;          // 0x0000000141E3F52C
void sub_000000014152FF00();                     // 0x000000014152FF00

// Returns the crash-dump lock, setting up the dump state on first use (lock, cleared fields, the "No Minidumps"
// setting).
// 0x0000000140B578A0
_RTL_SRWLOCK* sub_0000000140B578A0()
{
    if (!(g_0000000141FA40B0 & 1))
    {
        g_0000000141FA40B0 |= 1;
        InitializeSRWLock(&g_0000000141FA40B8);
        g_0000000141FA40C0 = 0;
        g_0000000141FA40C8 = 0;
        // the callee reads neither its first nor its third argument and the image sets neither: the values passed here aren't
        // known (one that isn't 0 gives the image's order of the two stores)
        SRegLoadValue(0, "No Minidumps", 1, &g_0000000141E3F52C);
        atexit(sub_000000014152FF00);
    }
    return &g_0000000141FA40B8;
}
