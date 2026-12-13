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

// Builds a box centred on the origin reaching the given distance along every axis.
// 0x0000000141057450
Value_141057450* sub_0000000141057450(Value_141057450* pValue, float fValue)
{
    Vec3_141057450 tMax;
    tMax.a[0] = fValue;
    tMax.a[1] = fValue;
    tMax.a[2] = fValue;
    Vec3_141057450 tMin;
    tMin.a[0] = -fValue;
    tMin.a[1] = -fValue;
    tMin.a[2] = -fValue;
    sub_00000001409B6710(pValue, &tMin, &tMax);
    return pValue;
}
