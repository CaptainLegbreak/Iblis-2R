extern "C" double __cdecl log2(double x);

typedef unsigned long long uint64_t;

template <class T> inline const T& Min_1414F12F0(const T& a, const T& b) { return (b < a) ? b : a; }
template <class T> inline const T& Max_1414F12F0(const T& a, const T& b) { return (a < b) ? b : a; }

// A histogram keyed by the power of two a sample falls in (a std::map; operator[] is 0x1414F1420).
struct Histogram_1414F12F0
{
    uint64_t& sub_00000001414F1420(const uint64_t& nKey);   // 0x00000001414F1420
};

// Running statistics of samples.
struct Stats_1414F12F0
{
    uint64_t nCount;                        // 0x00
    uint64_t nSum;                          // 0x08
    uint64_t nMin;                          // 0x10
    uint64_t nMax;                          // 0x18
    double fMean;                           // 0x20
    Histogram_1414F12F0 tHistogram;         // 0x28

    Stats_1414F12F0& sub_00000001414F12F0(uint64_t nSample);
};

// Adds one sample: count, sum, min, max, mean, and the histogram bucket floor(log2(sample)) (0 for 0).
// 0x00000001414F12F0
Stats_1414F12F0& Stats_1414F12F0::sub_00000001414F12F0(uint64_t nSample)
{
    ++nCount;
    nSum += nSample;
    if (nCount == 1)
    {
        nMin = nSample;
        nMax = nSample;
    }
    else
    {
        nMin = Min_1414F12F0(nSample, nMin);
        nMax = Max_1414F12F0(nSample, nMax);
    }
    fMean = (double)nSum / (double)nCount;
    uint64_t nBucket = nSample ? (uint64_t)log2((double)nSample) : 0;
    ++tHistogram.sub_00000001414F1420(nBucket);
    return *this;
}
