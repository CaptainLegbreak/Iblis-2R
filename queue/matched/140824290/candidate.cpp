template <class T> inline const T& Clamp_140824290(const T& v, const T& lo, const T& hi) { return v < lo ? lo : hi < v ? hi : v; }

struct Range_140824290 { char pad[8]; int nMin; int nMax; };

// 0x0000000140824290
int sub_0000000140824290(const Range_140824290* r, const int* pValue)
{
    int n = *pValue;
    return Clamp_140824290(n, r->nMin, r->nMax);
}
