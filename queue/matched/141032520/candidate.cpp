// iblis: fp:fast
#include <xmmintrin.h>

extern float g_0000000142068548;   // 0x0000000142068548
struct Vec_141032520
{
    float a[2];

    Vec_141032520() {}
    explicit Vec_141032520(float n) { a[0] = n; a[1] = n; }
    Vec_141032520(const Vec_141032520& t) { a[0] = t.a[0]; a[1] = t.a[1]; }
    Vec_141032520 operator*(float f) const
    {
        Vec_141032520 t = *this;
        for (unsigned int i = 0; i < 2; ++i)
            t.a[i] *= f;
        return t;
    }
    Vec_141032520 operator/(float f) const { return *this * (1.0f / f); }
};

struct Sink_1410335F0
{
    char unk0x00[0x8];
    Vec_141032520 tSum;                     // 0x08
    Vec_141032520 tAverage;                 // 0x10
    float fWeight;                          // 0x18
    unsigned int nCount;                    // 0x1C
    char unk0x20[0x38];
    unsigned int nPending;                  // 0x58

    void Flush(unsigned int nNew);   // 0x00000001410335F0
    void Finish();
};

// Adds what is still pending, then works out the average of the weighted sum; with no weight it is the default value, and
// so is the sum when nothing was added.
// 0x0000000141032520
void Sink_1410335F0::Finish()
{
    if (nPending != 0)
    {
        Flush(nPending);
        nPending = 0;
    }
    if (fWeight != 0.0f)
    {
        tAverage = tSum / fWeight;
    }
    else
    {
        tAverage = Vec_141032520(g_0000000142068548);
        if (nCount == 0)
        {
            tSum = Vec_141032520(g_0000000142068548);
        }
    }
}
