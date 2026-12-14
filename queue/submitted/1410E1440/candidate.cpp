struct Vec3_141057450
{
    float a[3];
};

struct Value_141057450
{
    Vec3_141057450 tMin;
    Vec3_141057450 tMax;
};

void sub_00000001409B6710(Value_141057450* pValue, const Vec3_141057450* pMin, const Vec3_141057450* pMax);   // 0x00000001409B6710

struct Shape_1410E1440
{
    char aUnknown00[0x18];
    float aMin[3];              // 0x18
    float aMax[3];              // 0x24
};

// Builds a box from the shape's stored corners.
// 0x00000001410E1440
Value_141057450* sub_00000001410E1440(const Shape_1410E1440* pThis, Value_141057450* pValue)
{
    Vec3_141057450 tMax;
    tMax.a[0] = pThis->aMax[0];
    tMax.a[1] = pThis->aMax[1];
    tMax.a[2] = pThis->aMax[2];
    Vec3_141057450 tMin;
    tMin.a[0] = pThis->aMin[0];
    tMin.a[1] = pThis->aMin[1];
    tMin.a[2] = pThis->aMin[2];
    sub_00000001409B6710(pValue, &tMin, &tMax);
    return pValue;
}
