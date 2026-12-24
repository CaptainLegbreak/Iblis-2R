#include "D2R/Allocator.h"
extern "C" __declspec(noreturn) void __cdecl _invalid_parameter_noinfo_noreturn();

// The STL allocator's deallocate on the engine allocator: a block of 4 KB or more was over-aligned by hand, so
// its real start sits in the word before it (checked against the 32-byte limit).
// 0x0000000140752EC0
void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes)
{
    if (nBytes >= 0x1000)
    {
        const unsigned long long nContainer = static_cast<unsigned long long*>(pMemory)[-1];
        const unsigned long long nBackShift = reinterpret_cast<unsigned long long>(pMemory) - nContainer;
        if (!(nBackShift >= 8 && nBackShift <= 0x27))
            _invalid_parameter_noinfo_noreturn();
        pMemory = reinterpret_cast<void*>(nContainer);
    }
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}
