// iblis: std:c++17
typedef unsigned long long U64;
int sub_0000000140279360(U64 nValue);   // 0x0000000140279360
struct Weights
{
    double* pData;                          // 0x00
    U64 nSize;                              // 0x08
    U64 nCapacity : 63;                     // 0x10
    U64 bNotOwned : 1;

    double* begin() { double* p = pData; return p; }
    double* end()  { return &pData[nSize]; }
    double& operator[](long long n) { return pData[n]; }
};
void sub_000000014027B420(Weights* pThis, U64 nSize);   // 0x000000014027B420
// iblis: differs the same object, seen through the types this unit names

struct Zones_140279650
{
    char unk0x000[0x20];
    U64 nSeed;                              // 0x020
    char unk0x028[0x230];
    U64 nZones;                             // 0x258
};
struct Picker_140279650
{
    int nLast;                              // 0x00: the turn nZone belongs to, or -1
    int nZone;                              // 0x04
    Weights tWeights;                       // 0x08
    U64 nStart;                             // 0x20
    int nStep;                              // 0x28
    U64 Value(int n) const { return nStart + (long long)n * nStep; }
};

struct WeightIterator
{
    double* p;
    WeightIterator(double* pWeight) : p(pWeight) {}
    double& operator*() const { return *p; }
    WeightIterator& operator++() { ++p; return *this; }
    bool operator!=(const WeightIterator& t) const { return p != t.p; }
};
inline void Add(WeightIterator tBegin, WeightIterator tEnd, double fValue)
{
    // non-original: the end through a reference, which is how the original's registers fall.
    const WeightIterator& rEnd = tEnd;
    for (; tBegin != rEnd; ++tBegin)
        *tBegin += fValue;
}
inline void Fill(double* pBegin, double* pEnd, double fValue)
{
    for (; pBegin != pEnd; ++pBegin)
        *pBegin = fValue;
}
inline double Hash(U64 nValue, U64 nSeed) { return static_cast<unsigned int>(sub_0000000140279360(nValue ^ nSeed)) * (1.0 / 4294967296.0); }

// Picks the zone of a turn: the same turn always gives the same zone, and a zone picked lately is less likely.
// 0x0000000140279650
int sub_0000000140279650(Picker_140279650* pThis, const Zones_140279650* pZones, int nTurn)
{
    if (pThis->nLast == nTurn)
        return pThis->nZone;
    if (nTurn < pThis->nLast)
        pThis->nLast = -1;
    const U64 nSeed = pZones->nSeed;
    const U64 nZones = pZones->nZones;
    if (pThis->nLast == -1)
    {
        const U64 nValue = pThis->nStart + (long long)-1 * pThis->nStep;
        const double fZones = (double)nZones;
        const int nZone = (int)(static_cast<unsigned int>(sub_0000000140279360(nValue ^ nSeed)) * (1.0 / 4294967296.0) * fZones);
        sub_000000014027B420(&pThis->tWeights, nZones);
        const double fWeight = 1.0 / (fZones - 1.0);
        Fill(pThis->tWeights.pData, pThis->tWeights.pData + pThis->tWeights.nSize, fWeight);
        pThis->tWeights[nZone] = 0.0;
    }
    for (int nNow = pThis->nLast + 1; nNow <= nTurn; ++nNow)
    {
        long long nZone = nZones - 1;
        const double fRandom = Hash(pThis->Value(nNow), nSeed);
        double fSum = 0.0;
        double fShare = 0.0;
        const U64 nCount = pThis->tWeights.nSize;
        for (double* p = pThis->tWeights.pData; p != pThis->tWeights.pData + nCount; ++p)
        {
            fSum += *p;
            if (fSum > fRandom)
            {
                fShare = *p / (double)(long long)(nZones - 1);
                nZone = p - pThis->tWeights.pData;
                break;
            }
        }
        Add(pThis->tWeights.begin(), pThis->tWeights.end(), fShare);
        pThis->tWeights[nZone] = 0.0;
        pThis->nLast = nNow;
        pThis->nZone = (int)nZone;
    }
    return pThis->nZone;
}
