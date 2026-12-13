#include "D2Assert.h"

struct sub_00000001402C1CF0_Entry { char* pData; void* pExtra; };
extern sub_00000001402C1CF0_Entry g_0000000141E14C40[];   // 0x0000000141E14C40
void sub_00000001402C1C90();   // 0x00000001402C1C90
void sub_00000001402C0CA0(unsigned char nType, void* pA, void* pB, void* pC, void* pUnused5, void* pUnused6, void* pUnused7, void (*pfnCallback)(), void* pTable);   // 0x00000001402C0CA0

// 0x00000001402C1CF0
void sub_00000001402C1CF0(unsigned char nType, void* pA, void* pB, void* pC)
{
    D2_ASSERT(nType >= 1 && nType <= 3);
    sub_00000001402C0CA0(nType, pA, pB, pC, 0, 0, 0, sub_00000001402C1C90, g_0000000141E14C40[nType].pData + 0x260);
}
