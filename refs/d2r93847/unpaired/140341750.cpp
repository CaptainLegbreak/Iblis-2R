struct D2DynamicPathStrc;
struct D2FloatVector
{
    float fX;
    float fY;
};

extern "C" float atan2f(float fFirst, float fSecond); // 0x00000001412E7300
float PATH_WrapDirectionValue(float fValue, float fMin, float fMax); // 0x0000000140343890
void PATH_SetFacingDirection(D2DynamicPathStrc* pPath, float fDirection); // 0x0000000140341530

static __forceinline const float& ClampDirection(const float& fValue, const float& fMin, const float& fMax)
{
    return fValue < fMin ? fMin : fValue > fMax ? fMax : fValue;
}

// 0x0000000140341750
void PATH_FaceVector(D2DynamicPathStrc* pPath, const D2FloatVector* pVector)
{
    if (!pPath)
        return;

    const float fY = pVector->fY;
    const float fX = pVector->fX;
    if (fY * fY + fX * fX > 1.1754943508222875e-35f)
    {
        const float fMaximumDirection = 64.0f;
        const float fAngle = -atan2f(fX, fY) - 2.356194496154785f;
        const float fWrapped = PATH_WrapDirectionValue(fAngle, -3.1415927410125732f, 3.1415927410125732f);
        const float fScaled = (fWrapped - (-3.1415927410125732f)) * 10.18591594696045f + 0.0f;
        PATH_SetFacingDirection(pPath, ClampDirection(fScaled, 0.0f, fMaximumDirection));
    }
}
