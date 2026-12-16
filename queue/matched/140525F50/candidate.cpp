extern "C" float __cdecl powf(float fBase, float fExponent);

template <class T>
inline const T& Clamp_140525F50(const T& tValue, const T& tMin, const T& tMax)
{
    return tValue < tMin ? tMin : (tMax < tValue ? tMax : tValue);
}

// Applies a contrast adjustment in linear space: undoes the gamma, blends the value toward 0.5 by fContrast, clamps it
// to [0, 1] and reapplies the gamma.
// 0x0000000140525F50
float sub_0000000140525F50(float fValue, float fContrast, float fGamma)
{
    float fBase = fValue;
    fValue = 1.0f;
    fContrast = powf(fBase, 1.0f / fGamma) * fContrast + (1.0f - fContrast) * 0.5f;
    return powf(Clamp_140525F50(fContrast, 0.0f, fValue), fGamma);
}
