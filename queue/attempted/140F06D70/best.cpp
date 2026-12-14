struct Vec3_140F06D70
{
    float v[3];
};

struct Box_140F06D70
{
    Vec3_140F06D70 vMin;                             // +0x00
    Vec3_140F06D70 vMax;                             // +0x0C
};

inline float Min_140F06D70(float a, float b) { return a < b ? a : b; }
inline float Max_140F06D70(float a, float b) { return a > b ? a : b; }

inline Vec3_140F06D70 MinVec_140F06D70(const Vec3_140F06D70& a, const Vec3_140F06D70& b)
{
    Vec3_140F06D70 r;
    r.v[0] = Min_140F06D70(a.v[0], b.v[0]);
    r.v[1] = Min_140F06D70(a.v[1], b.v[1]);
    r.v[2] = Min_140F06D70(a.v[2], b.v[2]);
    return r;
}

inline Vec3_140F06D70 MaxVec_140F06D70(const Vec3_140F06D70& a, const Vec3_140F06D70& b)
{
    Vec3_140F06D70 r;
    r.v[0] = Max_140F06D70(a.v[0], b.v[0]);
    r.v[1] = Max_140F06D70(a.v[1], b.v[1]);
    r.v[2] = Max_140F06D70(a.v[2], b.v[2]);
    return r;
}

// Grows the box to contain the point.
// 0x0000000140F06D70
void sub_0000000140F06D70(Box_140F06D70* pBox, const Vec3_140F06D70* pPoint)
{
    pBox->vMin = MinVec_140F06D70(pBox->vMin, *pPoint);
    pBox->vMax = MaxVec_140F06D70(pBox->vMax, *pPoint);
}
