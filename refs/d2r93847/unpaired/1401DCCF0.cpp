// The count at +0x08 as an int, through Fog's NarrowCast (asserts the value fits).
#include "D2Assert.h"

template <typename T>
inline T NarrowCast(long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

struct sub_00000001401DCCF0_Object
{
    char _unk0x00[0x8];
    long long nCount;                                // +0x08
};

// 0x00000001401DCCF0
int sub_00000001401DCCF0(sub_00000001401DCCF0_Object* pObject)
{
    return NarrowCast<int>(pObject->nCount);
}
