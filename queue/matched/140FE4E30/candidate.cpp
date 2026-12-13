struct Range_140FE4E30 { float fMin; float fMax; };

// 0x0000000140FE4E30
float sub_0000000140FE4E30(const Range_140FE4E30* pRange, float fT)
{
    return (pRange->fMax - pRange->fMin) * fT + pRange->fMin;
}
