#include <xmmintrin.h>
#include <math.h>

struct D2ActiveRoomStrc;
struct D2IntPoint_140245E30
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2PathPoint_140245E30
{
    unsigned short nX;                      // 0x00
    unsigned short nY;                      // 0x02
};
#pragma pack(push, 1)
struct D2DynamicPathStrc
{
    unsigned short nXOffset;                // 0x000
    unsigned short nXPos;                   // 0x002
    unsigned short nYOffset;                // 0x004
    unsigned short nYPos;                   // 0x006
    char unk0x008[0x20 - 0x08];
    D2ActiveRoomStrc* pRoom;                // 0x020
    char unk0x028[0x50 - 0x28];
    int nSkillId;                        // 0x050
    char unk0x054[0x5C - 0x54];
    int nCollisionPattern;                  // 0x05C
    char unk0x060[4];
    unsigned int nMoveTestCollisionMask;    // 0x064
    char unk0x068[0x8E - 0x68];
    D2IntPoint_140245E30 tDirection;     // 0x08E
    D2IntPoint_140245E30 tVelocity;      // 0x096
    char unk0x09E[2];
    int bCollisionValid;                        // 0x0A0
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

struct Vector2_140245E30
{
    float fX;
    float fY;

    __forceinline Vector2_140245E30(float x, float y) : fX(x), fY(y) {}
    __forceinline Vector2_140245E30 operator*(float f) const { return Vector2_140245E30(fX * f, fY * f); }
    __forceinline Vector2_140245E30 operator+(const Vector2_140245E30& v) const { return Vector2_140245E30(fX + v.fX, fY + v.fY); }
};
__forceinline Vector2_140245E30 Normalize_140245E30(const Vector2_140245E30& v)
{
    const float fSquared = v.fX * v.fX + v.fY * v.fY;
    if (fSquared > 1.1754943508222875e-35f)
        return v * (1.0f / _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(fSquared))));
    return v;
}
bool sub_0000000140245C10(D2DynamicPathStrc* pPath);   // 0x0000000140245C10
float sub_0000000140226AF0(float fValue, float fFromLow, float fFromHigh, float fToLow, float fToHigh);   // 0x0000000140226AF0

__forceinline float Dot_140245E30(const Vector2_140245E30& v, float fX, float fY)
{
    return v.fX * fX + v.fY * fY;
}

// Moves a path's velocity on by some ticks and sets the step it takes. A steered path slows down when it walks against its
// axis or something blocks the way.
// 0x0000000140245E30
void sub_0000000140245E30(D2DynamicPathStrc* pPath, float fTicks)
{
    
    if (pPath->nAcceleration != 0 && ++pPath->nAccelerationSteps >= 5)
    {
        int nVelocity = (int)((float)pPath->nAcceleration * fTicks); nVelocity += pPath->bCollisionValid;
        pPath->bCollisionValid = nVelocity;
        if (nVelocity > pPath->nMaxVelocity)
        {
            pPath->nAcceleration = 0;
            pPath->bCollisionValid = pPath->nMaxVelocity;
        }
        else if (nVelocity < 0)
        {
            pPath->bCollisionValid = 0;
        }
        pPath->nAccelerationSteps = 0;
    }

    float fFactor = 1.0f;
    if (pPath->nSkillId == 17)
    {
        float fTarget;
        float fPull;
        if (pPath->fUnk240 == 0.0f && pPath->fUnk244 == 0.0f)
        {
            fPull = 0.2f;
            fTarget = 1.0f;
        }
        else
        {
            fPull = 0.6f;
            float fToLow = 0.2f;
            float fToHigh = 0.6f;
            float fFromLow = 0.0f;
            float fFromHigh = 1.0f;
            if (sub_0000000140245C10(pPath))
            {
                fToLow = 0.6f;
                fToHigh = 0.8f;
                fFromLow = cosf(1.57079637f);
                fFromHigh = cosf(0.785398185f);
            }
            Vector2_140245E30 tDirection = Normalize_140245E30(Vector2_140245E30((float)pPath->tDirection.nX, (float)pPath->tDirection.nY));
            fTarget = sub_0000000140226AF0(Dot_140245E30(tDirection, pPath->fAxisX, pPath->fAxisY), fFromLow, fFromHigh, fToLow, fToHigh);
        }
        
        

        // A critically damped spring that pulls the speed to its target.
        const float fRate = fPull * fPull * 500.0f;
        float fSpeed = pPath->fSpeed;
        float fChange = pPath->fSpeedChange;
        const float fForce = (fSpeed - fTarget) * fRate * fRate;
        const float fSeconds = fTicks / 25.0f;
        const float fDamp = fSeconds * fRate + 1.0f;
        fChange -= fForce * fSeconds;
        fChange /= fDamp * fDamp;
        fSpeed += fSeconds * fChange;
        pPath->fSpeedChange = fChange;
        fFactor = fSpeed;
        if (fTarget == 1.0f && fFactor >= 0.99f)
            fFactor = 1.0f;
        pPath->fTargetSpeed = fTarget;
        pPath->fSpeed = fFactor;
    }

    const int nVelocity = (int)((float)(pPath->bCollisionValid << 10) * fTicks * fFactor) >> 6;
    pPath->tVelocity.nX = (pPath->tDirection.nX * nVelocity) >> 12;
    pPath->tVelocity.nY = (pPath->tDirection.nY * nVelocity) >> 12;
}
