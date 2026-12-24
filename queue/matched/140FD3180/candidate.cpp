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

// Builds a box centred on the origin reaching the given distance along every axis.
// 0x0000000140FD3180
Value_140FD3180* sub_0000000140FD3180(Value_140FD3180* pValue, float fValue)
{
    Vec3_140FD3180 tMax;
    tMax.a[0] = fValue;
    tMax.a[1] = fValue;
    tMax.a[2] = fValue;
    Vec3_140FD3180 tMin;
    tMin.a[0] = -fValue;
    tMin.a[1] = -fValue;
    tMin.a[2] = -fValue;
    sub_0000000140943AC0(pValue, &tMin, &tMax);
    return pValue;
}
