// Debug.cpp: runs 0x1405174A0 on the cached first-game lookup, asserting it exists.

#include "D2Assert.h"

void* sub_0000000140405790();   // 0x0000000140405790
// iblis: differs the verified body leaves the cached lookup in rax and this caller uses it as the result
int sub_00000001405174A0(void* pGameData);   // 0x00000001405174A0

// 0x0000000140429050
int sub_0000000140429050()
{
    void* pGameData = sub_0000000140405790();
#line 126 "D2Game\\src\\Debug\\Debug.cpp"
    D2_ASSERT(pGameData);
    if (!pGameData)
    {
        return 0;
    }
    return sub_00000001405174A0(pGameData);
}
