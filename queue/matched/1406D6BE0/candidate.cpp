#include "D2R/Allocator.h"
struct Holder_1406D6BE0
{
    char _pad00[0x08];
    void* pMemory;                  // 0x08
};

// Frees the held block, if any.
// 0x00000001406D6BE0
void sub_00000001406D6BE0(Holder_1406D6BE0* pHolder)
{
    void* pMemory = pHolder->pMemory;
    if (pMemory)
    {
        GetAllocator()->Free(pMemory);
    }
}
