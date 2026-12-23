// iblis: fp:fast
#include <xmmintrin.h>

struct Real_141032150
{
    float x;
    float y;
    float z;
    float w;
};
struct Vec_141032150
{
    int x;
    int y;
    int z;
    int w;

    Vec_141032150() {}
    explicit Vec_141032150(int n) { x = n; y = n; z = n; w = n; }
    Vec_141032150(int nX, int nY, int nZ, int nW) { x = nX; y = nY; z = nZ; w = nW; }
    int& operator[](unsigned int i) { return (&x)[i]; }
    const int& operator[](unsigned int i) const { return (&x)[i]; }
    Vec_141032150 operator*(float f) const { Real_141032150 r; for (unsigned int i = 0; i < 4; ++i) (&r.x)[i] = (float)(&x)[i] * f; Vec_141032150 t; for (unsigned int i = 0; i < 4; ++i) (&t.x)[i] = (int)(&r.x)[i]; return t; }
    Vec_141032150 operator/(float f) const { return *this * (1.0f / f); }
};

Vec_141032150* sub_0000000141032140(Vec_141032150* p);   // 0x0000000141032140
// iblis: differs the result comes back through the pointer, which the caller reads it from

struct Sink_141032BD0
{
    char unk0x00[0x8];
    Vec_141032150 tSum;                     // 0x08
    Vec_141032150 tAverage;                 // 0x18
    float fWeight;                          // 0x28
    unsigned int nCount;                    // 0x2C
    char unk0x30[0x38];
    unsigned int nPending;                  // 0x68

    void Flush(unsigned int nNew);   // 0x0000000141032BD0
    void Finish();
};

// Adds what is still pending, then works out the average of the weighted sum; with no weight it is the default value, and
// so is the sum when nothing was added.
// 0x0000000141032150
void Sink_141032BD0::Finish()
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
        Vec_141032150 tNone;
        tAverage = *sub_0000000141032140(&tNone);
        if (nCount == 0)
        {
            Vec_141032150 tNone;
            tSum = *sub_0000000141032140(&tNone);
        }
    }
}
