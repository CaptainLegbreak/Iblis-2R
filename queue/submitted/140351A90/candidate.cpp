#include "D2Assert.h"

void sub_0000000140366C40(void* pFirst, void* pSecond, void* pThird);   // 0x0000000140366C40

// 0x0000000140351A90
int sub_0000000140351A90(void* pFirst, void* pSecond, void* pThird, int nType)
{
    D2_ASSERT(nType == 1);
    sub_0000000140366C40(pFirst, pSecond, pThird);
    return 0;
}
