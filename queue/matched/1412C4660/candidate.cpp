// Whether the processor has all four features this code path needs (bits 2, 4, 5 and 12 of the cached CPU flags).
// The flags are detected on first use and published with a compare-exchange; a thread that loses the race hands its
// copy to the (empty) release hook.
#include <intrin.h>

struct CpuFlags_1412C67D0
{
    unsigned int nFlags;                    // 0x00
    unsigned int nUnused;                   // 0x04
};

CpuFlags_1412C67D0 sub_00000001412C67D0(void* pUnused);   // 0x00000001412C67D0
void sub_000000014005F410(void* pMemory, unsigned long long nSize);   // 0x000000014005F410
// iblis: differs the empty release hook; callers pass the value and a size, its own definition takes none

extern volatile long long g_0000000141F67F48;   // 0x0000000141F67F48

__forceinline unsigned int GetCpuFlags()
{
    long long nCurrent = g_0000000141F67F48;
    if ((unsigned int)nCurrent)
        return (unsigned int)nCurrent;
    CpuFlags_1412C67D0 tFlags = sub_00000001412C67D0(nullptr);
    long long nNew = *(long long*)&tFlags;
    if (_InterlockedCompareExchange64(&g_0000000141F67F48, nNew, nCurrent) != nCurrent)
        sub_000000014005F410((void*)nNew, 0);
    return *(volatile unsigned int*)&g_0000000141F67F48;
}

__forceinline bool HasCpuFeature(unsigned int nBit)
{
    return (GetCpuFlags() >> nBit) & 1;
}

// 0x00000001412C4660
bool sub_00000001412C4660()
{
    return HasCpuFeature(2) && HasCpuFeature(4) && HasCpuFeature(5) && HasCpuFeature(12);
}
