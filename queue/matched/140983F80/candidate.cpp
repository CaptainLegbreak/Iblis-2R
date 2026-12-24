// A key of a piecewise-linear curve: from nX on, the value is nY plus the 16.16 slope times the distance.
struct Key_140983F80
{
    int nX;                             // 0x00
    int nY;                             // 0x04
    int nSlope;                         // 0x08
    char aUnknown0C[0x14];              // 0x0C
};

struct Curve_140983F80
{
    char aUnknown00[0x19];              // 0x00
    bool bEnabled;                      // 0x19
    char aUnknown1A[2];                 // 0x1A
    int nDefaultSlope;                  // 0x1C
    unsigned int nKeys;                 // 0x20
    unsigned int nLastKey;              // 0x24
    char aUnknown28[0x10];              // 0x28
    Key_140983F80 aKeys[1];             // 0x38
};

// 16.16 product, rounded half away from zero.
inline int FixedRound_140983F80(long long nValue)
{
    return (int)((nValue - (nValue < 0) + 0x8000) >> 16);
}

// Evaluates the curve at nX, starting the key search from the key found last time.
// 0x0000000140983F80
int sub_0000000140983F80(Curve_140983F80* pCurve, int nX)
{
    if (!pCurve->nKeys || !pCurve->bEnabled)
        return FixedRound_140983F80((long long)pCurve->nDefaultSlope * nX);

    unsigned int nKey = pCurve->nLastKey;
    while (nKey < pCurve->nKeys - 1 && nX >= pCurve->aKeys[nKey + 1].nX)
        ++nKey;
    if (nKey)
    {
        Key_140983F80* pKey = &pCurve->aKeys[nKey];
        do
        {
            if (nX >= pKey->nX)
                break;
            --pKey;
        } while (--nKey);
    }
    pCurve->nLastKey = nKey;

    if (!nKey && nX < pCurve->aKeys[0].nX)
        return FixedRound_140983F80((long long)(nX - pCurve->aKeys[0].nX) * pCurve->nDefaultSlope) + pCurve->aKeys[0].nY;

    return FixedRound_140983F80((long long)(nX - pCurve->aKeys[nKey].nX) * pCurve->aKeys[nKey].nSlope) + pCurve->aKeys[nKey].nY;
}
