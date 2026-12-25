#include "D2Assert.h"
#include <math.h>
#include <xmmintrin.h>
extern "C" float cosf(float fValue);
extern "C" float sinf(float fValue);
struct StaticPath_1400C0A60
{
    unsigned char pad00[0x10];
    unsigned int nX;                            // 0x10
    unsigned int nY;                            // 0x14
};
struct DynamicPath_1400C0A60
{
    union
    {
        struct
        {
            int nPrecisionX;                    // 0x00
            int nPrecisionY;                    // 0x04
        };
        struct
        {
            unsigned short wOffsetX;            // 0x00
            unsigned short wX;                  // 0x02
            unsigned short wOffsetY;            // 0x04
            unsigned short wY;                  // 0x06
        };
    };
};
struct Unit_1400C0A60
{
    int nUnitType;                              // 0x00
    unsigned char pad04[4];
    unsigned int nUnitId;                       // 0x08
    unsigned char pad0C[0x2C];
    union
    {
        StaticPath_1400C0A60* pStaticPath;      // 0x38
        DynamicPath_1400C0A60* pDynamicPath;    // 0x38
    };
};
struct Vector_1400C0A60
{
    float fX;
    float fY;
    Vector_1400C0A60() {}
    Vector_1400C0A60(float x, float y) : fX(x), fY(y) {}
    Vector_1400C0A60 operator*(float fScale) const { return Vector_1400C0A60(fX * fScale, fY * fScale); }
    float LengthSquared() const { return fY * fY + fX * fX; }
    Vector_1400C0A60 Normalized() const { return *this * (1.0f / _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(LengthSquared())))); }
};
inline unsigned int GetX_1400C0A60(Unit_1400C0A60* pUnit)
{
    switch (pUnit->nUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    }
    if (pUnit->pDynamicPath)
        return pUnit->pDynamicPath->wX;
    return 0;
}
inline unsigned int GetY_1400C0A60(Unit_1400C0A60* pUnit)
{
    switch (pUnit->nUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    }
    if (pUnit->pDynamicPath)
        return pUnit->pDynamicPath->wY;
    return 0;
}
inline int PATH_GetPrecisionX(const DynamicPath_1400C0A60* pPath) { D2_ASSERT(pPath); return pPath->nPrecisionX; }
inline int PATH_GetPrecisionY(const DynamicPath_1400C0A60* pPath) { D2_ASSERT(pPath); return pPath->nPrecisionY; }

struct PlayerInput_1400C0CE0
{
    Vector_1400C0A60 vStick;                    // 0x00
    Vector_1400C0A60 vAim;                      // 0x08
    char a10[0xA8];
};
struct Input_1400C0CE0
{
    char a000[0xD2C];
    PlayerInput_1400C0CE0 aPlayers[8];          // 0xD2C
};
struct Unit_140236A90;
float sub_0000000140236A90(Unit_140236A90* pUnit);   // 0x0000000140236A90
void sub_00000001400C0A60(void* pUnused, Unit_1400C0A60* pUnit, const Vector_1400C0A60* pDirection, int* pX, int* pY);   // 0x00000001400C0A60
extern unsigned int g_0000000141C79000[8];   // 0x0000000141C79000

// The player's place among the eight, or -1.
inline unsigned int GetPlayerIndex(const Unit_1400C0A60* pUnit)
{
    if (pUnit && pUnit->nUnitType == 0)
    {
        for (unsigned int i = 0; i < 8; ++i)
            if (g_0000000141C79000[i] == pUnit->nUnitId)
                return i;
    }
    return -1;
}

// Where the unit stands, and the unit vector to what it aims at: the point its stick picks, or straight ahead while the stick rests.
// 0x00000001400C0CE0
void sub_00000001400C0CE0(Input_1400C0CE0* pInput, Unit_1400C0A60* pUnit, Vector_1400C0A60* pOrigin, Vector_1400C0A60* pDirection)
{
    int nX = 0;
    int nY = 0;
    const unsigned long long nPlayer = GetPlayerIndex(pUnit);
    
#define P tPlayer.
PlayerInput_1400C0CE0& tPlayer = pInput->aPlayers[nPlayer];
    switch (pUnit->nUnitType)
    {
    case 2:
    case 4:
    case 5:
        pOrigin->fX = (float)GetX_1400C0A60(pUnit);
        pOrigin->fY = (float)GetY_1400C0A60(pUnit);
        break;
    default:
        if (pUnit->pDynamicPath)
        {
            pOrigin->fX = (float)PATH_GetPrecisionX(pUnit->pDynamicPath) * 1.52587890625e-05f;
            pOrigin->fY = (float)PATH_GetPrecisionY(pUnit->pDynamicPath) * 1.52587890625e-05f;
        }
        break;
    }
    if (P vStick.fX == 0.0f && P vStick.fY == 0.0f)
    {
        const float fAngle = sub_0000000140236A90(reinterpret_cast<Unit_140236A90*>(pUnit));
        const float fSin = sinf(fAngle);
        const Vector_1400C0A60 v(fSin, cosf(fAngle));
        *pDirection = v.Normalized();
    }
    else
    {
        sub_00000001400C0A60(pInput, pUnit, &P vAim, &nX, &nY);
        pDirection->fX = (float)nX - pOrigin->fX;
        pDirection->fY = (float)nY - pOrigin->fY;
        *pDirection = pDirection->Normalized();
    }
}
