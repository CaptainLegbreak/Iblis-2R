template <class T> inline const T& Clamp_1407B3190(const T& v, const T& lo, const T& hi) { return v < lo ? lo : hi < v ? hi : v; }

struct Range_1407B3190 { char pad[8]; int nMin; int nMax; };

// 0x00000001407B3190
int sub_00000001407B3190(const Range_1407B3190* r, const int* pValue)
{
    int n = *pValue;
    return Clamp_1407B3190(n, r->nMin, r->nMax);
}
