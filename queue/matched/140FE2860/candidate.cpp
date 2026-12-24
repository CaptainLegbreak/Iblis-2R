struct Vec3_0000000140FE2860
{
    float a[3];
};

inline Vec3_0000000140FE2860 operator-(const Vec3_0000000140FE2860& v)
{
    Vec3_0000000140FE2860 r;
    for (int i = 0; i < 3; ++i)
        r.a[i] = -v.a[i];
    return r;
}

struct Box_0000000140FE2860
{
    Vec3_0000000140FE2860 tMin;
    Vec3_0000000140FE2860 tMax;

    void Set(const Vec3_0000000140FE2860& tNewMin, const Vec3_0000000140FE2860& tNewMax)
    {
        tMin = tNewMin;
        tMax = tNewMax;
    }
};

struct Capsule_0000000140FE2860
{
    char pad0[0x60];
    float fRadius;
    float fHeight;

    void GetBounds(Box_0000000140FE2860* pBox);
};

// The capsule's bounding box: the radius on X and Z, the radius plus half the height on Y; the minimum corner is the
// maximum negated element by element.
// 0x0000000140FE2860
void Capsule_0000000140FE2860::GetBounds(Box_0000000140FE2860* pBox)
{
    float fRadius = this->fRadius;
    float fExtent = fHeight * 0.5f + fRadius;
    Vec3_0000000140FE2860 tMax = { { fRadius, fExtent, fRadius } };
    Vec3_0000000140FE2860 tMin = -tMax;
    pBox->Set(tMin, tMax);
}
