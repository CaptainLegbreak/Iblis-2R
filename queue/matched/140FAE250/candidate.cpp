// iblis: fp:fast
#include <xmmintrin.h>

extern float g_0000000141F78F58;   // 0x0000000141F78F58
struct Vec_140FAE250
{
    float a[2];

    Vec_140FAE250() {}
    explicit Vec_140FAE250(float n) { a[0] = n; a[1] = n; }
    Vec_140FAE250(const Vec_140FAE250& t) { a[0] = t.a[0]; a[1] = t.a[1]; }
    Vec_140FAE250 operator*(float f) const
    {
        Vec_140FAE250 t = *this;
        for (unsigned int i = 0; i < 2; ++i)
            t.a[i] *= f;
        return t;
    }
    Vec_140FAE250 operator/(float f) const { return *this * (1.0f / f); }
};

struct Sink_140FAF320
{
    char unk0x00[0x8];
    Vec_140FAE250 tSum;                     // 0x08
    Vec_140FAE250 tAverage;                 // 0x10
    float fWeight;                          // 0x18
    unsigned int nCount;                    // 0x1C
    char unk0x20[0x38];
    unsigned int nPending;                  // 0x58

    void Flush(unsigned int nNew);   // 0x0000000140FAF320
    void Finish();
};

// Adds what is still pending, then works out the average of the weighted sum; with no weight it is the default value, and
// so is the sum when nothing was added.
// 0x0000000140FAE250
void Sink_140FAF320::Finish()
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
        tAverage = Vec_140FAE250(g_0000000141F78F58);
        if (nCount == 0)
        {
            tSum = Vec_140FAE250(g_0000000141F78F58);
        }
    }
}
