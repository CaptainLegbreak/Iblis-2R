void* operator new(size_t nSize);   // 0x000000014123AFD0

struct sub_0000000141337E30_CriticalSection
{
    char _unk0x00[0x28];
};

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(sub_0000000141337E30_CriticalSection* lpCriticalSection);

// Constructor written as a plain function: allocates and initialises the critical section it owns.
// 0x0000000141337E30
sub_0000000141337E30_CriticalSection** sub_0000000141337E30(sub_0000000141337E30_CriticalSection** ppSection)
{
    *ppSection = new sub_0000000141337E30_CriticalSection;
    InitializeCriticalSection(*ppSection);
    return ppSection;
}
