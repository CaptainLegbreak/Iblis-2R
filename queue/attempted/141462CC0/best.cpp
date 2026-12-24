extern "C" double __cdecl log2(double x);

typedef unsigned long long uint64_t;

template <class T> inline const T& Min_141462CC0(const T& a, const T& b) { return (b < a) ? b : a; }
template <class T> inline const T& Max_141462CC0(const T& a, const T& b) { return (a < b) ? b : a; }

// A histogram keyed by the power of two a sample falls in (a std::map; operator[] is 0x141462DF0).
struct Histogram_141462CC0
{
    uint64_t& sub_0000000141462DF0(const uint64_t& nKey);   // 0x0000000141462DF0
};

// Running statistics of samples.
struct Stats_141462CC0
{
    uint64_t nCount;                        // 0x00
    uint64_t nSum;                          // 0x08
    uint64_t nMin;                          // 0x10
    uint64_t nMax;                          // 0x18
    double fMean;                           // 0x20
    Histogram_141462CC0 tHistogram;         // 0x28

    Stats_141462CC0& sub_0000000141462CC0(uint64_t nSample);
};

// Adds one sample: count, sum, min, max, mean, and the histogram bucket floor(log2(sample)) (0 for 0).
// 0x0000000141462CC0
Stats_141462CC0& Stats_141462CC0::sub_0000000141462CC0(uint64_t nSample)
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
        nMin = Min_141462CC0(nSample, nMin);
        nMax = Max_141462CC0(nSample, nMax);
    }
    fMean = (double)nSum / (double)nCount;
    uint64_t nBucket = nSample ? (uint64_t)log2((double)nSample) : 0;
    ++tHistogram.sub_0000000141462DF0(nBucket);
    return *this;
}
