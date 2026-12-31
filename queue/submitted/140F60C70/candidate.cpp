// iblis: std:c++17
#include <emmintrin.h>
struct Range_140F60B80
{
    float fMin;                                 // 0x00
    float fMax;                                 // 0x04
};
struct Span_140F60B80
{
    float* pData;                               // 0x00
    unsigned int nCount;                        // 0x08

    Span_140F60B80(float* p, unsigned int n) : pData(p), nCount(n) {}
};
struct Vector3
{
    float fX;   // 0x00
    float fY;   // 0x04
    float fZ;   // 0x08

    Vector3();   // 0x00000001402DCFB0
    // iblis: differs the constructor of an array's elements, which only returns its object; the array's loop calls it
    Vector3(float x, float y, float z) : fX(x), fY(y), fZ(z) {}
};
inline Vector3 operator*(const Vector3& a, const Vector3& b) { return Vector3(a.fX * b.fX, a.fY * b.fY, a.fZ * b.fZ); }
// Three floats without the constructor call that Vector3 has here; Loose is the same as a temporary.
struct Bare { float a[3]; };
struct Loose { float a[3]; Loose() {} };
struct View_140F60AC0
{
    char* pData;            // 0x00
    unsigned int nCount;    // 0x08
    unsigned int nStride;   // 0x0C

    View_140F60AC0(char* p, unsigned int n, unsigned int nStep) : pData(p), nCount(n), nStride(nStep) {}
    Vector3& operator[](unsigned int i) const { return *(Vector3*)(pData + i * nStride); }
};
struct Curve
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual bool Sample(const Span_140F60B80& tTimes, const View_140F60AC0& tOut);   // 0x18
};
struct Quat
{
    float x, y, z, w;

    Quat(const Vector3& tRadians, int nAxes);   // 0x0000000140E859A0
};
// Turns a vector by a quaternion: v + 2 (q x c) + 2w c, with c = q x v. Returns the place of the result.
// The references to locals stand for the inlined vector helpers: with plain values the same instructions come out in other registers.
// 0x0000000140F67F20
static __declspec(noinline) Vector3* sub_0000000140F67F20(const Quat* pTurn, Vector3* pOut, const Vector3* pIn)
{
    const float fTwice = pTurn->w * 2.0f;
    const float fY = pIn->fY;
    const float fX = pIn->fX;
    const float fZ = pIn->fZ;
    const float& x = pTurn->x;
    const float y = pTurn->y;
    const float z = pTurn->z;

    const float cx = y * fZ - z * fY;
    float tcy = z * fX - x * fZ;
    float& cy = tcy;
    float tcz = x * fY - y * fX;
    float& cz = tcz;

    float tdx = y * cz - z * cy;
    float& dx = tdx;
    float tdy = z * cx - x * cz;
    float& dy = tdy;
    float dz = x * cy - y * cx;

    dx += dx;
    float tSumX = dx + fX;
    const float ty = dy * 2.0f;
    const float sy = cy * fTwice;
    const float sx = cx * fTwice;
    const float ry = ty + fY;
    const float fOutY = ry + sy;
    float tSumZ = dz + dz;
    tSumX += sx;
    float& fOutX = tSumX;
    tSumZ += fZ;
    float& rz = tSumZ;
    const float sz = cz * fTwice;
    const float fOutZ = rz + sz;

    pOut->fX = fOutX;
    pOut->fY = fOutY;
    pOut->fZ = fOutZ;
    return pOut;
}
// 0x0000000140F67EE0
static __declspec(noinline) Vector3* sub_0000000140F67EE0(Vector3* pOut, const Vector3* pDegrees)
{
    const float fDegreesToRadians = 0.017453292f;
    pOut->fX = pDegrees->fX * fDegreesToRadians;
    pOut->fY = pDegrees->fY * fDegreesToRadians;
    pOut->fZ = pDegrees->fZ * fDegreesToRadians;
    return pOut;
}
inline Vector3* Add(Vector3* pSum, const Vector3* const& pA, const Vector3* pB)
{
    Vector3& tSum = *pSum;
    tSum.fX = pA->fX + pB->fX;
    tSum.fY = pA->fY + pB->fY;
    tSum.fZ = pA->fZ + pB->fZ;
    return pSum;
}
// 0x0000000140F60AC0
static __declspec(noinline) void sub_0000000140F60AC0(View_140F60AC0* pOut, const View_140F60AC0* pLeft, const View_140F60AC0* pRight)
{
    for (unsigned int i = 0; i < pOut->nCount; ++i)
    {
        Bare tSum;
        (*pOut)[i] = *Add((Vector3*)&tSum, &(*pRight)[i], &(*pLeft)[i]);
    }
}
extern int g_0000000141E75CBC;   // 0x0000000141E75CBC
// 0x0000000140F60B80
static __declspec(noinline) void sub_0000000140F60B80(const Range_140F60B80* pRange, const Span_140F60B80* pIn, const Span_140F60B80* pOut)
{
    const Span_140F60B80& tOut = *pOut;
    const float fMin = pRange->fMin;
    const float fSpan = pRange->fMax - fMin;
    const __m128 vSpan = _mm_set1_ps(fSpan);
    const __m128 vMin = _mm_set1_ps(fMin);
    const float* pSrc = pIn->pData;
    float* pDst = tOut.pData;
    float* pEnd = pDst + pIn->nCount;
    for (; pDst <= pEnd - 4; pDst += 4, pSrc += 4)
        _mm_storeu_ps(pDst, _mm_add_ps(_mm_mul_ps(_mm_loadu_ps(pSrc), vSpan), vMin));
    for (; pDst < pEnd; ++pDst, ++pSrc)
        _mm_store_ss(pDst, _mm_set_ss(fSpan * *pSrc + fMin));
}

__forceinline unsigned int Bits(float f) { return _mm_cvtsi128_si32(_mm_castps_si128(_mm_set_ss(f))); }
inline Vector3* Turned(const Quat& tTurn, const Vector3& t, Vector3* const& pOut) { return sub_0000000140F67F20(&tTurn, pOut, &t); }
inline void TurnOne(const Quat& tTurn, const Vector3& t, Vector3& tOut)
{
    Bare tTurned;
    tOut = *sub_0000000140F67F20(&tTurn, (Vector3*)&tTurned, &t);
}
inline Quat FromDegrees(const Vector3& t)
{
    Bare tRadians;
    return Quat(*sub_0000000140F67EE0((Vector3*)&tRadians, &t), g_0000000141E75CBC);
}
inline Vector3 Scaled(Vector3 a, const Vector3& b) { a.fX *= b.fX; a.fY *= b.fY; a.fZ *= b.fZ; return a; }
inline Vector3* ScaledTo(Vector3* p, const Vector3* const& a, const Vector3* b) { Vector3& r = *p; r.fX = a->fX * b->fX; r.fY = a->fY * b->fY; r.fZ = a->fZ * b->fZ; return p; }
inline Vector3* ScaledTo2(Vector3* p, const Vector3* const& b, const Vector3* a) { Vector3& r = *p; r.fX = a->fX * b->fX; r.fY = a->fY * b->fY; r.fZ = a->fZ * b->fZ; return p; }
// Moves points by up to three curves over time, 128 at a time: scales them by the first, turns them by the angles of the second and adds the
// third. A curve that isn't there is left out; times with no distance between them give one value for all.
// 0x0000000140F60C70
void sub_0000000140F60C70(Curve* pMove, Curve* pTurn, Curve* pScale, const View_140F60AC0* pOut, const View_140F60AC0* pIn, const View_140F60AC0* pTimes, const Range_140F60B80* pRange)
{
    // Declared up here: the products then come out as step times index, as in the original.
    int k;
    Vector3 aValues[128];
    const unsigned int nCount = pTimes->nCount;
    for (unsigned int i = 0; i < nCount; i += 128)
    {
        const unsigned int nTimeStep = pTimes->nStride;
        const unsigned int nHere = nCount - i < 128 ? nCount - i : 128;
        View_140F60AC0 tOut(pOut->pData + pOut->nStride * i, nHere, pOut->nStride);
        View_140F60AC0 tFrom(pIn->pData + pIn->nStride * i, nHere, pIn->nStride);
        float* const pTime = (float*)(pTimes->pData + nTimeStep * i);
        unsigned int nTimes = nHere;
        if (nTimeStep == 0)
            nTimes = 1;
        Span_140F60B80 tTimes(pTime, nTimes);
        const float fSpan = pRange->fMax - pRange->fMin;
        // Neither infinite nor not a number.
        if (Bits(fSpan) != 0x7F800000 && Bits(fSpan) != 0xFF800000 && !((Bits(fSpan) & 0x7FFFFFFF) > 0x7F800000))
        {
            float aScaled[128];
            const Span_140F60B80 tScaled(aScaled, tTimes.nCount);
            sub_0000000140F60B80(pRange, &tTimes, &tScaled);
            tTimes = Span_140F60B80(tScaled.pData, tScaled.nCount);
        }
        unsigned int nStep = 0;
        if (nTimeStep != 0)
            nStep = sizeof(Vector3);
        if (pScale)
        {
            const View_140F60AC0 tValues((char*)aValues, tTimes.nCount, nStep);
            pScale->Sample(tTimes, tValues);
            const View_140F60AC0 tRead((char*)aValues, tTimes.nCount, nStep);
            for (k = 0; k < tOut.nCount; ++k)
            {
                tOut[k] = tFrom[k] * *(const Vector3*)((char*)aValues + nStep * k);
            }
            tFrom.pData = tOut.pData;
            tFrom.nStride = tOut.nStride;
        }
        if (pTurn)
        {
            const View_140F60AC0 tValues((char*)aValues, tTimes.nCount, nStep);
            pTurn->Sample(tTimes, tValues);
            const View_140F60AC0 tRead((char*)aValues, tTimes.nCount, nStep);
            if (nTimeStep == 0)
            {
                const Quat tTurn(*sub_0000000140F67EE0((Vector3*)&Loose(), &aValues[0]), g_0000000141E75CBC);
                for (k = 0; k < tOut.nCount; ++k)
                {
                    tOut[k] = *sub_0000000140F67F20(&tTurn, (Vector3*)&Loose(), &tFrom[k]);
                }
            }
            else
            {
                for (k = 0; k < tOut.nCount; ++k)
                {
                    const Quat tTurn(*sub_0000000140F67EE0((Vector3*)&Loose(), &tRead[k]), g_0000000141E75CBC);
                    tOut[k] = *sub_0000000140F67F20(&tTurn, (Vector3*)&Loose(), &tFrom[k]);
                }
            }
            tFrom.pData = tOut.pData;
            tFrom.nStride = tOut.nStride;
        }
        if (pMove)
        {
            const View_140F60AC0 tValues((char*)aValues, tTimes.nCount, nStep);
            pMove->Sample(tTimes, tValues);
            const View_140F60AC0 tMoves((char*)aValues, nHere, nStep);
            sub_0000000140F60AC0(&tOut, &tFrom, &tMoves);
        }
    }
}
