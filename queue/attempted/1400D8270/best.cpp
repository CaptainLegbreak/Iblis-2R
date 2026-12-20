#include <xmmintrin.h>
#include <math.h>

struct StaticPath_1400D8270
{
    unsigned char pad00[0x10];
    unsigned int nX;                            // 0x10
    unsigned int nY;                            // 0x14
};

struct DynamicPath_1400D8270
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

struct Unit_1400D8270
{
    int nUnitType;                              // 0x00
    unsigned char pad04[0x34];
    union
    {
        StaticPath_1400D8270* pStaticPath;      // 0x38
        DynamicPath_1400D8270* pDynamicPath;    // 0x38
    };
};

struct Vector_1400D8270
{
    float fX;
    float fY;
    Vector_1400D8270() {}
    Vector_1400D8270(float x, float y) : fX(x), fY(y) {}
    Vector_1400D8270 operator*(float fScale) const { return Vector_1400D8270(fX * fScale, fY * fScale); }
    float Dot(const Vector_1400D8270& v) const { return fY * v.fY + fX * v.fX; }
    float LengthSquared() const { return fY * fY + fX * fX; }
};

inline unsigned int GetX_1400D8270(Unit_1400D8270* pUnit)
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

inline unsigned int GetY_1400D8270(Unit_1400D8270* pUnit)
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

// Picks, among the points 11 to 13 steps along pDirection from the unit (or from *pX, *pY without a unit), the
// rounded one whose heading best follows pDirection, and writes it to *pX, *pY.
// 0x00000001400D8270
void sub_00000001400D8270(void* pUnused, Unit_1400D8270* pUnit, const Vector_1400D8270* pDirection, int* pX, int* pY)
{
    Vector_1400D8270 vOrigin;
    if (pUnit)
    {
        switch (pUnit->nUnitType)
        {
        case 2:
        case 4:
        case 5:
            vOrigin.fX = (float)GetX_1400D8270(pUnit);
            vOrigin.fY = (float)GetY_1400D8270(pUnit);
            break;
        default:
            if (pUnit->pDynamicPath)
            {
                vOrigin.fX = (float)pUnit->pDynamicPath->nPrecisionX * 1.52587890625e-05f;
                vOrigin.fY = (float)pUnit->pDynamicPath->nPrecisionY * 1.52587890625e-05f;
            }
            break;
        }
    }
    else
    {
        vOrigin.fX = (float)*pX;
        vOrigin.fY = (float)*pY;
    }

    Vector_1400D8270 vBest;
    float fBestDot = -1.0f;
    for (int i = 11; i <= 13; ++i)
    {
        Vector_1400D8270 vStep = *pDirection * (float)i;
        float fX = roundf(vStep.fX + vOrigin.fX);
        float fY = roundf(vStep.fY + vOrigin.fY);
        Vector_1400D8270 vDelta(fX - vOrigin.fX, fY - vOrigin.fY);
        Vector_1400D8270 vNormal = vDelta * (1.0f / _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(vDelta.LengthSquared()))));
        float fDot = vNormal.Dot(*pDirection);
        if (fDot > fBestDot)
        {
            vBest.fX = fX;
            vBest.fY = fY;
            fBestDot = fDot;
        }
    }
    *pX = (int)vBest.fX;
    *pY = (int)vBest.fY;
}
