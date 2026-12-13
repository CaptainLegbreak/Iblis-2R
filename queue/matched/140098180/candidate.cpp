#include "D2Assert.h"

struct sub_0000000140098180_State
{
    char aUnknown00[0xC];
    int nMode;                              // 0x0C
    char aUnknown10[0x1C - 0x10];
    int nValue1C;                           // 0x1C
    int nValue20;                           // 0x20
};

// 0x0000000140098180
void sub_0000000140098180(sub_0000000140098180_State* pState)
{
    D2_ASSERT(pState);
    pState->nValue20 = 1;
    pState->nValue1C = 0;
    D2_ASSERT(pState->nMode != 2);
}
