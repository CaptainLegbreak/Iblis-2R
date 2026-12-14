// 0x00000001410D7F20  evaluates the first two points of a curve into the output, the second offset from the first

struct Curve_1410D7F20
{
    float* pValues;                                  // +0x00
    unsigned int nCount;                             // +0x08
};

struct Output_1410D7F20
{
    float* pValues;                                  // +0x00
};

void sub_00000001410D7E60(Curve_1410D7F20* pCurve, Output_1410D7F20* pOut, int nIndex, int nStep, float* pValue);   // 0x00000001410D7E60

// 0x00000001410D7F20
void sub_00000001410D7F20(Curve_1410D7F20* pCurve, Output_1410D7F20* pOut)
{
    float fValue = 0.0f;
    if (pCurve->nCount > 0)
    {
        sub_00000001410D7E60(pCurve, pOut, 0, 1, &fValue);
        pOut->pValues[0] = fValue;
        fValue += pCurve->pValues[1];
        pOut->pValues[1] = fValue;
        sub_00000001410D7E60(pCurve, pOut, 1, 1, &fValue);
    }
}
