#include "D2Assert.h"

struct sub_000000014027DBF0_Inner
{
    void* pUnk00;
    void* pUnk08;
};

struct sub_000000014027DBF0_Outer
{
    char pad0x00[0x100];
    sub_000000014027DBF0_Inner* pInner;     // 0x100
};

// 0x000000014027DBF0
void* sub_000000014027DBF0(sub_000000014027DBF0_Outer* pOuter)
{
    D2_ASSERT(pOuter);
    return pOuter->pInner->pUnk08;
}
