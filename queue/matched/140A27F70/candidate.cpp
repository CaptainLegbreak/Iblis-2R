#include "D2R/Allocator.h"
void* sub_0000000140A27E00(void* pMemory);   // 0x0000000140A27E00

// Allocates a 0x68-byte object from the engine allocator and constructs it.
// 0x0000000140A27F70
void* sub_0000000140A27F70()
{
    void* pMemory = GetAllocator()->Allocate(0x68, 0x10);
    if (pMemory)
        return sub_0000000140A27E00(pMemory);
    return nullptr;
}
