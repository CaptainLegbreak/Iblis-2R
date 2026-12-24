#include "D2Assert.h"

void sub_000000014031B7D0(void* pFirst, void* pSecond, void* pThird);   // 0x000000014031B7D0

// 0x0000000140306860
int sub_0000000140306860(void* pFirst, void* pSecond, void* pThird, int nType)
{
    D2_ASSERT(nType == 1);
    sub_000000014031B7D0(pFirst, pSecond, pThird);
    return 0;
}
