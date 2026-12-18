#include "D2Assert.h"

// This local view extends beyond the current shared path declaration.
struct D2DynamicPathStrc
{
    unsigned char pad0[0x234];
    float fField234;
};

// 0x00000001403418E0
float PATH_GetFloatField234(const D2DynamicPathStrc* pPath)
{
#line 3191 "D2Common\\src\\Path\\Path.cpp"
    D2_ASSERT(pPath);
    return pPath->fField234;
}

