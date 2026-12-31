#include <emmintrin.h>
struct Vec4_140FBE230 { float x, y, z, w; };
struct Settings_140FBE230
{
    char a00[0x50];
    unsigned int nRows;          // 0x50
    Vec4_140FBE230 aRows[4];     // 0x54
};
extern "C" double fabs(double);
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(fabs, memset)
// 0x00000001400AFBD0
static __declspec(noinline) float sub_00000001400AFBD0(float f)
{
    return (float)fabs(f);
}
// This callee was built with /fp:fast (its compare has no unordered jump; submitted alone as 0x14079AE30 that way)
// and the function below was not. The pragma stands for the two units' options and changes nothing else.
#pragma float_control(precise, off, push)
// 0x000000014079AE30
static __declspec(noinline) bool sub_000000014079AE30(const Vec4_140FBE230& a, const Vec4_140FBE230& b)
{
    for (unsigned int i = 0; i < 4; ++i)
        if ((&a.x)[i] != (&b.x)[i])
            return false;
    return true;
}
#pragma float_control(pop)
__forceinline float Floor(const float f) { return (float)(_mm_cvtss_si32(_mm_set_ss(f + f - 0.5f)) >> 1); }
__forceinline float Ceil(const float f) { return (float)-(_mm_cvtss_si32(_mm_set_ss(-0.5f - (f + f))) >> 1); }
__forceinline bool IsZero(const Vec4_140FBE230& v)
{
    Vec4_140FBE230 tZero;
    memset(&tZero, 0, sizeof(tZero));
    return sub_000000014079AE30(v, tZero);
}
// Snaps the values of four rows to the whole numbers that lie within a thousandth, clears the rows that are
// all but zero, and leaves out the empty rows at the end.
// 0x0000000140FBE230
void sub_0000000140FBE230(Settings_140FBE230* pSettings, unsigned int nColumns)
{
    for (unsigned int r = 0; r < 4; ++r)
    {
        for (unsigned int c = 0; c < nColumns; ++c)
        {
            float f = (&pSettings->aRows[r].x)[c];
            const float fFloor = Floor(f);
            if (sub_00000001400AFBD0(f - fFloor) < 0.001f)
                f = (&pSettings->aRows[r].x)[c] = fFloor;
            const float fCeil = Ceil(f);
            if (sub_00000001400AFBD0(f - fCeil) < 0.001f)
                (&pSettings->aRows[r].x)[c] = fCeil;
        }
    }
    for (unsigned int r = 0; r < 4; ++r)
    {
        float fMax = 0.0f;
        for (unsigned int c = 0; c < nColumns; ++c)
            fMax = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(fMax), _mm_set_ss(sub_00000001400AFBD0((&pSettings->aRows[r].x)[c]))));
        if (fMax < 0.001f)
            _mm_storeu_ps(&pSettings->aRows[r].x, _mm_setzero_ps());
    }
    if (IsZero(pSettings->aRows[3]) && pSettings->nRows == 4)
        pSettings->nRows = 3;
    if (IsZero(pSettings->aRows[2]) && pSettings->nRows == 3)
        pSettings->nRows = 2;
    if (IsZero(pSettings->aRows[1]) && pSettings->nRows == 2)
        pSettings->nRows = 1;
}
