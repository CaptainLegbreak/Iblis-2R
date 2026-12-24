// Whether the processor has all four features this code path needs (bits 2, 4, 5 and 12 of the cached CPU flags).
// The flags are detected on first use and published with a compare-exchange; a thread that loses the race hands its
// copy to the (empty) release hook.
#include <intrin.h>

struct CpuFlags_141241C80
{
    unsigned int nFlags;                    // 0x00
    unsigned int nUnused;                   // 0x04
};

CpuFlags_141241C80 sub_0000000141241C80(void* pUnused);   // 0x0000000141241C80
void sub_0000000140063C80(void* pMemory, unsigned long long nSize);   // 0x0000000140063C80
// iblis: differs the empty release hook; callers pass the value and a size, its own definition takes none

extern volatile long long g_0000000141E78CD8;   // 0x0000000141E78CD8

__forceinline unsigned int GetCpuFlags()
{
    long long nCurrent = g_0000000141E78CD8;
    if ((unsigned int)nCurrent)
        return (unsigned int)nCurrent;
    CpuFlags_141241C80 tFlags = sub_0000000141241C80(nullptr);
    long long nNew = *(long long*)&tFlags;
    if (_InterlockedCompareExchange64(&g_0000000141E78CD8, nNew, nCurrent) != nCurrent)
        sub_0000000140063C80((void*)nNew, 0);
    return *(volatile unsigned int*)&g_0000000141E78CD8;
}

__forceinline bool HasCpuFeature(unsigned int nBit)
{
    return (GetCpuFlags() >> nBit) & 1;
}

// 0x000000014123FB10
bool sub_000000014123FB10()
{
    return HasCpuFeature(2) && HasCpuFeature(4) && HasCpuFeature(5) && HasCpuFeature(12);
}
