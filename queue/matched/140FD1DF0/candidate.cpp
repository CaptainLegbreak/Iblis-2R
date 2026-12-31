#include <emmintrin.h>

struct alignas(16) Vec4_140FD1DF0
{
    float x, y, z, w;

    Vec4_140FD1DF0();   // 0x00000001402DCFB0
};
struct Matrix_140FD1DF0
{
    Vec4_140FD1DF0 r[4];                    // 0x00
};
struct Rows_140FD1DF0
{
    struct Row { float x, y, z, w; } r[4];  // 0x00
};
struct alignas(16) Color_140FD1DF0
{
    int a[4];
};
struct Colors_140FD1DF0
{
    const Color_140FD1DF0* pData;           // 0x00
    unsigned int nStride;                   // 0x08

    __forceinline Colors_140FD1DF0() {}
};
struct ColorList_140FD1DF0
{
    const Color_140FD1DF0* pData;           // 0x00
    unsigned int nCount;                    // 0x08

    __forceinline bool IsEmpty() const { return !pData || !nCount; }
};
struct Streams_140FD1DF0
{
    char a00[0x18];
    __m128* pPositions;                     // 0x18
    unsigned int nPositions;                // 0x20
    unsigned int n24;                       // 0x24
    void* p28;                              // 0x28
    char a30[0x18];
    ColorList_140FD1DF0 tColors;            // 0x48
};
struct Outputs_140FD1DF0
{
    char a00[8];
    void* p08;                              // 0x08
    char a10[8];
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    char a28[8];
    void* p30;                              // 0x30
};
struct Job_140FD1DF0
{
    Matrix_140FD1DF0 tPlace;                // 0x00
    void* p40;                              // 0x40
    __m128* pPosition;                      // 0x48
    __m128* pPositionEnd;                   // 0x50
    Colors_140FD1DF0 tColors;               // 0x58
    void* p68;                              // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    void* p80;                              // 0x80
};
void sub_0000000140FD31F0(Job_140FD1DF0* pJob, float fRadius);   // 0x0000000140FD31F0
void sub_0000000140FD3BB0(Job_140FD1DF0* pJob, float fRadius);   // 0x0000000140FD3BB0
void sub_0000000140FD4510(Job_140FD1DF0* pJob, float fRadius);   // 0x0000000140FD4510

struct Sphere_140FD1DF0
{
    char a00[0x60];
    float fRadius;                          // 0x60
    float fInnerRadius;                     // 0x64

    void Sample(const Rows_140FD1DF0& tPlace, const Streams_140FD1DF0& tIn, const Outputs_140FD1DF0& tOut) const;
};

// Works through a sphere's points: on its surface alone where the two radii are the same, and otherwise for the outer radius and, unless it
// is zero, the inner one.
// 0x0000000140FD1DF0
void Sphere_140FD1DF0::Sample(const Rows_140FD1DF0& tPlace, const Streams_140FD1DF0& tIn, const Outputs_140FD1DF0& tOut) const
{
    if (tIn.nPositions == 0)
        return;
    const Color_140FD1DF0 tNone = { -1, -1, -1, -1 };
    Job_140FD1DF0 tJob;
    (Rows_140FD1DF0&)tJob.tPlace = tPlace;
    tJob.p40 = tIn.p28;
    tJob.pPosition = tIn.pPositions;
    tJob.pPositionEnd = (__m128*)((char*)tJob.pPosition + (tIn.nPositions << 4));
    tJob.tColors.pData = !tIn.tColors.IsEmpty() ? tIn.tColors.pData : &tNone;
    if (!tIn.tColors.IsEmpty()) tJob.tColors.nStride = 4; else tJob.tColors.nStride = 0;
    tJob.p68 = tOut.p18;
    tJob.p70 = tOut.p20;
    tJob.p78 = tOut.p08;
    tJob.p80 = tOut.p30;
    if (fInnerRadius >= fRadius - 1e-8f)
        sub_0000000140FD31F0(&tJob, fRadius);
    else if (fInnerRadius > 0.0f)
    {
        sub_0000000140FD3BB0(&tJob, fRadius);
        sub_0000000140FD4510(&tJob, fInnerRadius);
    }
    else
        sub_0000000140FD3BB0(&tJob, fRadius);
}
