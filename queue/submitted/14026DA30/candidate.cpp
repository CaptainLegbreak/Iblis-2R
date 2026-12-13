template <class T> inline const T& Min_14026DA30(const T& a, const T& b) { return (b < a) ? b : a; }
template <class T> inline const T& Max_14026DA30(const T& a, const T& b) { return (a < b) ? b : a; }
template <class T> inline const T& Clamp_14026DA30(const T& v, const T& lo, const T& hi)
{
    return (v < lo) ? lo : (hi < v) ? hi : v;
}

// Maps the value from [fFromLow, fFromHigh] onto [fToLow, fToHigh], kept inside the target range.
// 0x000000014026DA30
float sub_000000014026DA30(float fValue, float fFromLow, float fFromHigh, float fToLow, float fToHigh)
{
    float fResult = (fToHigh - fToLow) / (fFromHigh - fFromLow) * (fValue - fFromLow) + fToLow;
    return Clamp_14026DA30(fResult, Min_14026DA30(fToHigh, fToLow), Max_14026DA30(fToHigh, fToLow));
}
