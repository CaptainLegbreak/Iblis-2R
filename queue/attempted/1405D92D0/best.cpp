#include <math.h>
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

struct Shape_1405D92D0;
struct Pen_1405D92D0;
struct Drawer_1405D92D0
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void DrawCircle(Shape_1405D92D0* pShape, float fRadius, Pen_1405D92D0* pPen);   // +0x30
    virtual void v07(); virtual void v08();
    virtual void DrawRing(Shape_1405D92D0* pShape, float fRadius, float fWidth, Pen_1405D92D0* pPen);   // +0x48

    void sub_00000001405D92D0(Shape_1405D92D0* pShape, float fUnused, float fRadiusA, float fRadiusB, float fDistance, Pen_1405D92D0* pPen);
};

// The debug-draw step whose drawing is compiled out: only the singleton lookups are left.
inline void DrawSegments_1405D92D0()
{
    for (int i = 0; i < 33; i++) {
        sub_00000001407EA880();
        sub_00000001407EA880();
    }
}

// 0x00000001405D92D0
void Drawer_1405D92D0::sub_00000001405D92D0(Shape_1405D92D0* pShape, float fUnused, float fRadiusA, float fRadiusB, float fDistance, Pen_1405D92D0* pPen)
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
    DrawSegments_1405D92D0();
    int nFirst = (int)(fFirst / 0.19634955f) + 1;
    for (int i = 0; i < nFirst; i++)
        DrawSegments_1405D92D0();
    int nSecond = (int)(fSecond / 0.19634955f) + 1;
    for (int i = 0; i < nSecond; i++)
        DrawSegments_1405D92D0();
}
