#include <xmmintrin.h>
#include <math.h>

static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
struct D2ActiveRoomStrc;
struct D2IntPoint_140245C10
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2PathPoint_140245C10
{
    unsigned short nX;                      // 0x00
    unsigned short nY;                      // 0x02
};
#pragma pack(push, 1)
struct D2SteeredPath_140245C10
{
    unsigned short nXOffset;                // 0x000
    unsigned short nXPos;                   // 0x002
    unsigned short nYOffset;                // 0x004
    unsigned short nYPos;                   // 0x006
    char unk0x008[0x20 - 0x08];
    D2ActiveRoomStrc* pRoom;                // 0x020
    char unk0x028[0x50 - 0x28];
    int nPathType;                          // 0x050
    char unk0x054[0x5C - 0x54];
    int nCollisionPattern;                  // 0x05C
    char unk0x060[4];
    unsigned int nMoveTestCollisionMask;    // 0x064
    char unk0x068[0x8E - 0x68];
    D2IntPoint_140245C10 tDirection;     // 0x08E
    D2IntPoint_140245C10 tVelocity;      // 0x096
    char unk0x09E[2];
    int nVelocity;                          // 0x0A0
    char unk0x0A4[4];
    int nMaxVelocity;                       // 0x0A8
    int nAcceleration;                      // 0x0AC
    int nAccelerationSteps;                 // 0x0B0
    char unk0x0B4[0x22C - 0xB4];
    float fAxisX;                           // 0x22C
    float fAxisY;                           // 0x230
    char unk0x234[0x240 - 0x234];
    float fUnk240;                          // 0x240
    float fUnk244;                          // 0x244
    char unk0x248[0x254 - 0x248];
    float fTargetSpeed;                     // 0x254
    float fSpeed;                           // 0x258
    float fSpeedChange;                     // 0x25C
};
#pragma pack(pop)

struct Vector2_140245C10
{
    float fX;
    float fY;

    __forceinline Vector2_140245C10(float x, float y) : fX(x), fY(y) {}
    __forceinline Vector2_140245C10& operator*=(float f) { fX *= f; fY *= f; return *this; }
    __forceinline Vector2_140245C10 operator/(float f) const { const float k = 1.0f / f; return Vector2_140245C10(fX * k, fY * k); }
    __forceinline Vector2_140245C10& Scaled(float f) { fX *= f; fY *= f; return *this; }
    __forceinline Vector2_140245C10 operator*(float f) const { return Vector2_140245C10(f * fX, f * fY); }
    __forceinline Vector2_140245C10 operator+(const Vector2_140245C10& v) const { return Vector2_140245C10(fX + v.fX, fY + v.fY); }
};
__forceinline Vector2_140245C10 Normalize_140245C10(const Vector2_140245C10& v)
{
    const float fSquared = v.fX * v.fX + v.fY * v.fY;
    if (fSquared > 1.1754943508222875e-35f)
        return v * (1.0f / _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(fSquared))));
    return v;
}
template <class T>
__forceinline const T& Max_140245C10(const T& a, const T& b)
{
    return a > b ? a : b;
}
__forceinline Vector2_140245C10 operator*(float f, const Vector2_140245C10& v) { return Vector2_140245C10(f * v.fX, f * v.fY); }
// The nearest of the eight directions, as a step to the edge of the unit square.
__forceinline Vector2_140245C10 SnapToGrid_140245C10(const Vector2_140245C10& v)
{
    const float fAngle = roundf(atan2f(v.fY, v.fX) / 0.785398185f) * 0.785398185f;
    const float fCos = cosf(fAngle);
    const float fSin = sinf(fAngle);
    return Vector2_140245C10(fCos, fSin) * (1.0f / Max_140245C10(fabsf(fCos), fabsf(fSin)));
}

__declspec(noalias) int sub_00000001402641F0(D2ActiveRoomStrc* pRoom, unsigned short nFromX, unsigned short nFromY, unsigned short* pToX, unsigned short* pToY, int nPattern, unsigned int nMask);   // 0x00000001402641F0

__forceinline D2PathPoint_140245C10 ToPoint(const Vector2_140245C10& v) { D2PathPoint_140245C10 t; t.nX = (unsigned short)v.fX; t.nY = (unsigned short)v.fY; return t; }

__forceinline D2PathPoint_140245C10 MakePoint(float x, float y) { D2PathPoint_140245C10 t; t.nX = (unsigned short)x; t.nY = (unsigned short)y; return t; }
// Whether something blocks the way within three subtiles of the next one, in the direction the player steers to.
// 0x0000000140245C10
bool sub_0000000140245C10(D2SteeredPath_140245C10* pPath)
{
    const Vector2_140245C10 tDirection = Normalize_140245C10(Vector2_140245C10((float)pPath->tDirection.nX, (float)pPath->tDirection.nY));
    const float fStepAngle = roundf(atan2f(tDirection.fY, tDirection.fX) / 0.785398185f) * 0.785398185f;
    float o_fStepX = cosf(fStepAngle);
    float& fStepX = o_fStepX;
    struct W_fStepY_6 { float v; }; W_fStepY_6 w_fStepY; w_fStepY.v = sinf(fStepAngle);
    const float fStepScale = 1.0f / Max_140245C10(fabsf(fStepX), fabsf(w_fStepY.v));
    fStepX *= fStepScale;
    w_fStepY.v *= fStepScale;
    w_fStepY.v = pPath->nYPos + 0.5f + w_fStepY.v;
    fStepX = pPath->nXPos + 0.5f + fStepX;
    const float fLookAngle = roundf(atan2f(pPath->fAxisY, pPath->fAxisX) / 0.785398185f) * 0.785398185f;
    struct W_fLookX_8 { float v; }; W_fLookX_8 w_fLookX; w_fLookX.v = cosf(fLookAngle); float& fLookX = w_fLookX.v;
    float fLookY = sinf(fLookAngle);
    const float fLookScale = 1.0f / Max_140245C10(fabsf(fLookX), fabsf(fLookY));
    fLookX *= fLookScale;
    fLookY *= fLookScale;
            for (unsigned int nTwice = 0; nTwice < 2; ++nTwice) {}
    fLookX *= 3.0f;
    fLookY *= 3.0f;
    fLookY += w_fStepY.v; fLookX += fStepX;
    D2PathPoint_140245C10 tPoint; tPoint = ToPoint(Vector2_140245C10(fLookX, fLookY));
    return sub_00000001402641F0(pPath->pRoom, (unsigned short)fStepX, (unsigned short)w_fStepY.v, &tPoint.nX, &tPoint.nY, pPath->nCollisionPattern, pPath->nMoveTestCollisionMask) != 0;
}
