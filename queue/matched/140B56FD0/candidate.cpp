#include "D2R/Allocator.h"
// Allocates 16-byte aligned memory; a zero size asks for one byte.
// 0x0000000140B56FD0
void* sub_0000000140B56FD0(unsigned long long nSize)
{
    return GetAllocator()->Allocate(nSize ? nSize : 1, 16);
}
