#include "D2R/Allocator.h"
// Allocates through the default allocator; a zero size is bumped to one byte.
// 0x0000000140B3AB00
void* sub_0000000140B3AB00(void* pUnused, unsigned long long nSize, unsigned long long nAlign)
{
    return GetAllocator()->Allocate(nSize ? nSize : 1, nAlign);
}
