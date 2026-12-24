struct Vec3_0000000140FCB7B0
{
    float a[3];
};

inline Vec3_0000000140FCB7B0 operator-(const Vec3_0000000140FCB7B0& v)
{
    Vec3_0000000140FCB7B0 r;
    for (int i = 0; i < 3; ++i)
        r.a[i] = -v.a[i];
    return r;
}

struct Box_0000000140FCB7B0
{
    Vec3_0000000140FCB7B0 tMin;
    Vec3_0000000140FCB7B0 tMax;

    void Set(const Vec3_0000000140FCB7B0& tNewMin, const Vec3_0000000140FCB7B0& tNewMax)
    {
        tMin = tNewMin;
        tMax = tNewMax;
    }
};

struct Capsule_0000000140FCB7B0
{
    char pad0[0x60];
    float fRadius;
    float fHeight;

    void GetBounds(Box_0000000140FCB7B0* pBox);
};

// The capsule's bounding box: the radius on X and Z, half the height on Y; the minimum corner is the
// maximum negated element by element.
// 0x0000000140FCB7B0
void Capsule_0000000140FCB7B0::GetBounds(Box_0000000140FCB7B0* pBox)
{
    float fRadius = this->fRadius;
    float fExtent = fHeight * 0.5f;
    Vec3_0000000140FCB7B0 tMax = { { fRadius, fExtent, fRadius } };
    Vec3_0000000140FCB7B0 tMin = -tMax;
    pBox->Set(tMin, tMax);
}
