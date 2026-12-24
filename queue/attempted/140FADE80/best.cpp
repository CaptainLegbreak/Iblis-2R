// iblis: fp:fast
#include <xmmintrin.h>

struct Real_140FADE80
{
    float x;
    float y;
    float z;
    float w;
};
struct Vec_140FADE80
{
    int x;
    int y;
    int z;
    int w;

    Vec_140FADE80() {}
    explicit Vec_140FADE80(int n) { x = n; y = n; z = n; w = n; }
    Vec_140FADE80(int nX, int nY, int nZ, int nW) { x = nX; y = nY; z = nZ; w = nW; }
    int& operator[](unsigned int i) { return (&x)[i]; }
    const int& operator[](unsigned int i) const { return (&x)[i]; }
    Vec_140FADE80 operator*(float f) const { Real_140FADE80 r; for (unsigned int i = 0; i < 4; ++i) (&r.x)[i] = (float)(&x)[i] * f; Vec_140FADE80 t; for (unsigned int i = 0; i < 4; ++i) (&t.x)[i] = (int)(&r.x)[i]; return t; }
    Vec_140FADE80 operator/(float f) const { return *this * (1.0f / f); }
};

Vec_140FADE80* sub_0000000140FADE70(Vec_140FADE80* p);   // 0x0000000140FADE70
// iblis: differs the result comes back through the pointer, which the caller reads it from

struct Sink_140FAE900
{
    char unk0x00[0x8];
    Vec_140FADE80 tSum;                     // 0x08
    Vec_140FADE80 tAverage;                 // 0x18
    float fWeight;                          // 0x28
    unsigned int nCount;                    // 0x2C
    char unk0x30[0x38];
    unsigned int nPending;                  // 0x68

    void Flush(unsigned int nNew);   // 0x0000000140FAE900
    void Finish();
};

// Adds what is still pending, then works out the average of the weighted sum; with no weight it is the default value, and
// so is the sum when nothing was added.
// 0x0000000140FADE80
void Sink_140FAE900::Finish()
{
    if (nPending != 0)
    {
        Flush(nPending);
        nPending = 0;
    }
    if (fWeight != 0.0f)
    {
        tAverage = tSum * (1.0f / fWeight);
    }
    else
    {
        Vec_140FADE80 tNone;
        tAverage = *sub_0000000140FADE70(&tNone);
        if (nCount == 0)
        {
            Vec_140FADE80 tNone;
            tSum = *sub_0000000140FADE70(&tNone);
        }
    }
}
