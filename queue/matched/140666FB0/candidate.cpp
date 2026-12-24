#include "D2R/Allocator.h"
struct Holder_140666FB0
{
    char _pad00[0x08];
    void* pMemory;                  // 0x08
};

// Frees the held block, if any.
// 0x0000000140666FB0
void sub_0000000140666FB0(Holder_140666FB0* pHolder)
{
    void* pMemory = pHolder->pMemory;
    if (pMemory)
    {
        GetAllocator()->Free(pMemory);
    }
}
