struct Vec3_0000000141066B30
{
    float a[3];
};

inline Vec3_0000000141066B30 operator-(const Vec3_0000000141066B30& v)
{
    Vec3_0000000141066B30 r;
    for (int i = 0; i < 3; ++i)
        r.a[i] = -v.a[i];
    return r;
}

struct Box_0000000141066B30
{
    Vec3_0000000141066B30 tMin;
    Vec3_0000000141066B30 tMax;

    void Set(const Vec3_0000000141066B30& tNewMin, const Vec3_0000000141066B30& tNewMax)
    {
        tMin = tNewMin;
        tMax = tNewMax;
    }
};

struct Capsule_0000000141066B30
{
    char pad0[0x60];
    float fRadius;
    float fHeight;

    void GetBounds(Box_0000000141066B30* pBox);
};

// The capsule's bounding box: the radius on X and Z, the radius plus half the height on Y; the minimum corner is the
// maximum negated element by element.
// 0x0000000141066B30
void Capsule_0000000141066B30::GetBounds(Box_0000000141066B30* pBox)
{
    float fRadius = this->fRadius;
    float fExtent = fHeight * 0.5f + fRadius;
    Vec3_0000000141066B30 tMax = { { fRadius, fExtent, fRadius } };
    Vec3_0000000141066B30 tMin = -tMax;
    pBox->Set(tMin, tMax);
}
