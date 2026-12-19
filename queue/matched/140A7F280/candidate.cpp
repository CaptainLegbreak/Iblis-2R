#include "D2R/Allocator.h"
extern void* g_0000000141DEAF98;   // 0x0000000141DEAF98

void* sub_0000000140A7F110(void* pMemory);   // 0x0000000140A7F110
void sub_0000000140A7F1C0();   // 0x0000000140A7F1C0
void sub_0000000140A6C280(void (*pfnShutdown)());   // 0x0000000140A6C280

// 0x0000000140A7F280
void sub_0000000140A7F280()
{
    void* pMemory = GetAllocator()->Allocate(0xC8, 0x10);
    if (pMemory)
        pMemory = sub_0000000140A7F110(pMemory);
    g_0000000141DEAF98 = pMemory;
    sub_0000000140A6C280(sub_0000000140A7F1C0);
}
