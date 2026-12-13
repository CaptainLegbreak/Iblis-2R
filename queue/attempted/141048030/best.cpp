extern "C" void* __cdecl memset(void* pDst, int nValue, unsigned long long nSize);
extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memset, memcpy)

struct sub_0000000141048030_Range
{
    float aValues[2];                       // first and last key
};

struct sub_0000000141048030_Curve
{
    char pad00[0x18];
    float* pValues;                         // 0x18
    unsigned int nCount;                    // 0x20

    sub_0000000141048030_Range GetRange() const;
};

// Returns the first and last value, or zeros when the curve is empty.
// 0x0000000141048030
sub_0000000141048030_Range sub_0000000141048030_Curve::GetRange() const
{
    float aRange[2];
    if (nCount == 0)
    {
        memset(aRange, 0, sizeof(aRange));
    }
    else
    {
        aRange[0] = pValues[0];
        aRange[1] = pValues[nCount - 1];
    }
    return *reinterpret_cast<sub_0000000141048030_Range*>(aRange);
}
