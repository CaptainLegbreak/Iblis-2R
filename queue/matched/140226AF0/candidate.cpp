template <class T> inline const T& Min_140226AF0(const T& a, const T& b) { return (b < a) ? b : a; }
template <class T> inline const T& Max_140226AF0(const T& a, const T& b) { return (a < b) ? b : a; }
template <class T> inline const T& Clamp_140226AF0(const T& v, const T& lo, const T& hi)
{
    return (v < lo) ? lo : (hi < v) ? hi : v;
}

// Maps the value from [fFromLow, fFromHigh] onto [fToLow, fToHigh], kept inside the target range.
// 0x0000000140226AF0
float sub_0000000140226AF0(float fValue, float fFromLow, float fFromHigh, float fToLow, float fToHigh)
{
    float fResult = (fToHigh - fToLow) / (fFromHigh - fFromLow) * (fValue - fFromLow) + fToLow;
    return Clamp_140226AF0(fResult, Min_140226AF0(fToHigh, fToLow), Max_140226AF0(fToHigh, fToLow));
}
