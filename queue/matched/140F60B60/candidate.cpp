struct Range_140F60B60 { float fMin; float fMax; };

// 0x0000000140F60B60
float sub_0000000140F60B60(const Range_140F60B60* pRange, float fT)
{
    return (pRange->fMax - pRange->fMin) * fT + pRange->fMin;
}
