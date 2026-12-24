#include "D2R/Allocator.h"
extern void* g_0000000141CFBD70;   // 0x0000000141CFBD70

void* sub_0000000140A05380(void* pMemory);   // 0x0000000140A05380
void sub_0000000140A05430();   // 0x0000000140A05430
void sub_00000001409F2570(void (*pfnShutdown)());   // 0x00000001409F2570

// 0x0000000140A054F0
void sub_0000000140A054F0()
{
    void* pMemory = GetAllocator()->Allocate(0xC8, 0x10);
    if (pMemory)
        pMemory = sub_0000000140A05380(pMemory);
    g_0000000141CFBD70 = pMemory;
    sub_00000001409F2570(sub_0000000140A05430);
}
