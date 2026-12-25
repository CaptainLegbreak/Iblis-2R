#include <iso646.h>
#include <xmmintrin.h>
#include <math.h>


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
    unsigned char pad04[0x34];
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
    Vector_1400C0A60 operator*(float fScale) const { return Vector_1400C0A60(fScale * fX, fScale * fY); }
    float Dot(const Vector_1400C0A60& v) const { return fY * v.fY + fX * v.fX; }
    float LengthSquared() const { return fY * fY + fX * fX; }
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

// Picks, among the points 11 to 13 steps along pDirection from the unit (or from *pX, *pY without a unit), the
// rounded one whose heading best follows pDirection, and writes it to *pX, *pY.
// 0x00000001400C0A60
void sub_00000001400C0A60(void* pUnused, Unit_1400C0A60* pUnit, const Vector_1400C0A60* pDirection, int* pX, int* pY)
{
    const Vector_1400C0A60* pHeading = pDirection;
    // non-original: an empty loop (no code is left of it), for the weight of pUnused in the choice of home slots
    if ((int)(long long)pUnused)
    {
        for (int nOnce = 1; nOnce < 2; ++nOnce)
        {
        }
    }
    Vector_1400C0A60 vOrigin;
    if (pUnit)
    {
        switch (pUnit->nUnitType)
        {
        case 2:
        case 4:
        case 5:
            vOrigin.fX = (float)GetX_1400C0A60(pUnit);
            vOrigin.fY = (float)GetY_1400C0A60(pUnit);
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

    Vector_1400C0A60 vBest;
    float fBestDot = -1.0f;
    for (int i = 11; i <= 13; ++i)
    {
        Vector_1400C0A60 vStep = *pHeading * (float)i;
        float fX = roundf(vStep.fX + vOrigin.fX);
        float fY = roundf(vStep.fY + vOrigin.fY);   // non-original: read through a reference, for the order of the products below
        Vector_1400C0A60 vDelta(fX - vOrigin.fX, fY - vOrigin.fY);
    // non-original: an empty loop (no code is left of it), for the weight of pUnused in the choice of home slots
    if ((int)(long long)pUnused)
    {
        for (int nOnce = 1; nOnce < 2; ++nOnce)
        {
        }
    }
        Vector_1400C0A60 vNormal = vDelta * (1.0f / _mm_cvtss_f32((_mm_sqrt_ss(_mm_set_ss(vDelta.LengthSquared())))));
        float fDot = vNormal.fX * pHeading->fX + vNormal.fY * pHeading->fY;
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


