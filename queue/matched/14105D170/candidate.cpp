struct Vec3_140FD3180
{
    float a[3];
};

struct Value_140FD3180
{
    Vec3_140FD3180 tMin;
    Vec3_140FD3180 tMax;
};

void sub_0000000140943AC0(Value_140FD3180* pValue, const Vec3_140FD3180* pMin, const Vec3_140FD3180* pMax);   // 0x0000000140943AC0

struct Shape_14105D170
{
    char aUnknown00[0x18];
    float aMin[3];              // 0x18
    float aMax[3];              // 0x24
};

// Builds a box from the shape's stored corners.
// 0x000000014105D170
Value_140FD3180* sub_000000014105D170(const Shape_14105D170* pThis, Value_140FD3180* pValue)
{
    Vec3_140FD3180 tMax;
    tMax.a[0] = pThis->aMax[0];
    tMax.a[1] = pThis->aMax[1];
    tMax.a[2] = pThis->aMax[2];
    Vec3_140FD3180 tMin;
    tMin.a[0] = pThis->aMin[0];
    tMin.a[1] = pThis->aMin[1];
    tMin.a[2] = pThis->aMin[2];
    sub_0000000140943AC0(pValue, &tMin, &tMax);
    return pValue;
}
