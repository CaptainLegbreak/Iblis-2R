struct sub_000000014126C110_CriticalSection
{
    char _unk0x00[0x28];
};

struct sub_000000014126C110_Lock
{
    const void* pVTable;                             // +0x00
    sub_000000014126C110_CriticalSection tSection;   // +0x08
};

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(sub_000000014126C110_CriticalSection* lpCriticalSection);
extern const void* const g_0000000141EE6518;   // 0x0000000141EE6518

// Constructor written as a plain function.
// 0x000000014126C110
sub_000000014126C110_Lock* sub_000000014126C110(sub_000000014126C110_Lock* pLock)
{
    pLock->pVTable = &g_0000000141EE6518;
    InitializeCriticalSection(&pLock->tSection);
    return pLock;
}
