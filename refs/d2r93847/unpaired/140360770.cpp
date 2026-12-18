// The 64-bit count at +0x18 narrowed to 32 bits (Fog NarrowCast with its assert). Written from the disassembly.
#include "D2Assert.h"

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

struct sub_0000000140360770_Container
{
    char _unk0x00[0x18];
    unsigned long long nCount;                       // +0x18
};

// 0x0000000140360770
unsigned int sub_0000000140360770(const sub_0000000140360770_Container* pContainer)
{
    return NarrowCast<unsigned int>(pContainer->nCount);
}
