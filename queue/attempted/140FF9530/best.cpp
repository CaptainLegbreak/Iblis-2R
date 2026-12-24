// Converts eight floats to half precision (no round-to-even: small values are shifted into denormals, values past
// the half range saturate the exponent and mantissa bits).
typedef unsigned short HALF_140FF9530;

inline HALF_140FF9530 FloatToHalf_140FF9530(float fValue)
{
    unsigned int nValue = *(unsigned int*)&fValue;
    unsigned int nSign = (nValue >> 16) & 0x8000;
    nValue &= 0x7FFFFFFF;
    unsigned int nResult;
    if (nValue < 0x38800000)
    {
        unsigned int nShift = 113 - (nValue >> 23);
        if (nShift <= 31)
            nResult = (((nValue & 0x7FFFFF) + 0x800000) >> nShift) + 0x1000;
        else
            nResult = 0;
    }
    else
    {
        if (nValue > 0x47FFEFFF)
            nSign |= 0x7FFF;
        nResult = nValue > 0x47FFEFFF ? nValue : nValue - 0x37FFF000;
    }
    return (HALF_140FF9530)((nResult >> 13) | nSign);
}

// 0x0000000140FF9530
void sub_0000000140FF9530(const float* pSource, HALF_140FF9530* pDest)
{
    for (HALF_140FF9530* pEnd = pDest + 8; pDest < pEnd; ++pDest, ++pSource)
        *pDest = FloatToHalf_140FF9530(*pSource);
}
