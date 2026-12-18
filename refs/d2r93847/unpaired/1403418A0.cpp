#include "D2Assert.h"

// This local view extends beyond the current shared path declaration.
struct D2DynamicPathStrc
{
    unsigned char pad0[0x22C];
    unsigned char nField22C;
};

// 0x00000001403418A0
void* PATH_GetDataAddress22C(D2DynamicPathStrc* pPath)
{
#line 3184 "D2Common\\src\\Path\\Path.cpp"
    D2_ASSERT(pPath);
    return &pPath->nField22C;
}

