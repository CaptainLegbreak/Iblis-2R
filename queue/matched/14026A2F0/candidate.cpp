// Wraps fValue into the range [fMin, fMax): below the range it wraps down from fMax, above it wraps up from fMin.
extern "C" float __cdecl fmodf(float x, float y);

// 0x000000014026A2F0
float PATH_WrapDirectionValue(float fValue, float fMin, float fMax)
{
    if (fMin > fValue)
        fValue = fMax - fmodf(fMin - fValue, fMax - fMin);
    else if (fValue > fMax)
        fValue = fmodf(fValue - fMin, fMax - fMin) + fMin;

    if (fValue == fMax)
        return fMin;
    return fValue;
}
