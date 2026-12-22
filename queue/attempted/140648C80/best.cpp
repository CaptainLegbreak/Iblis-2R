#include <math.h>
struct Instance_1415BB0D0;
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30

struct Shape_140648C80;
struct Pen_140648C80;
struct Drawer_140648C80
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void DrawCircle(Shape_140648C80* pShape, float fRadius, Pen_140648C80* pPen);   // +0x30
    virtual void v07(); virtual void v08();
    virtual void DrawRing(Shape_140648C80* pShape, float fRadius, float fWidth, Pen_140648C80* pPen);   // +0x48

    void sub_0000000140648C80(Shape_140648C80* pShape, float fUnused, float fRadiusA, float fRadiusB, float fDistance, Pen_140648C80* pPen);
};

// The debug-draw step whose drawing is compiled out: only the singleton lookups are left.
inline void DrawSegments_140648C80()
{
    for (int i = 0; i < 33; i++) {
        sub_000000014085BA30();
        sub_000000014085BA30();
    }
}

// 0x0000000140648C80
void Drawer_140648C80::sub_0000000140648C80(Shape_140648C80* pShape, float fUnused, float fRadiusA, float fRadiusB, float fDistance, Pen_140648C80* pPen)
{
    float fDiff = fabsf(fRadiusA - fRadiusB);
    if (fDiff > fDistance)
        DrawCircle(pShape, fRadiusA > fRadiusB ? fRadiusA : fRadiusB, pPen);
    if (fRadiusA == fRadiusB)
        DrawRing(pShape, fRadiusA, fDistance, pPen);
    float fAngle = acosf(fDiff / fDistance);
    float fFirst, fSecond;
    if (fRadiusB > fRadiusA) {
        fFirst = fAngle;
        fSecond = 3.14159274f - fAngle;
    } else {
        fFirst = 3.14159274f - fAngle;
        fSecond = fAngle;
    }
    DrawSegments_140648C80();
    int nFirst = (int)(fFirst / 0.19634955f) + 1;
    for (int i = 0; i < nFirst; i++)
        DrawSegments_140648C80();
    int nSecond = (int)(fSecond / 0.19634955f) + 1;
    for (int i = 0; i < nSecond; i++)
        DrawSegments_140648C80();
}
