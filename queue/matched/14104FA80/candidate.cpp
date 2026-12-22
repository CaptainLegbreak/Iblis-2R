struct Vec3_000000014104FA80
{
    float a[3];
};

inline Vec3_000000014104FA80 operator-(const Vec3_000000014104FA80& v)
{
    Vec3_000000014104FA80 r;
    for (int i = 0; i < 3; ++i)
        r.a[i] = -v.a[i];
    return r;
}

struct Box_000000014104FA80
{
    Vec3_000000014104FA80 tMin;
    Vec3_000000014104FA80 tMax;

    void Set(const Vec3_000000014104FA80& tNewMin, const Vec3_000000014104FA80& tNewMax)
    {
        tMin = tNewMin;
        tMax = tNewMax;
    }
};

struct Capsule_000000014104FA80
{
    char pad0[0x60];
    float fRadius;
    float fHeight;

    void GetBounds(Box_000000014104FA80* pBox);
};

// The capsule's bounding box: the radius on X and Z, half the height on Y; the minimum corner is the
// maximum negated element by element.
// 0x000000014104FA80
void Capsule_000000014104FA80::GetBounds(Box_000000014104FA80* pBox)
{
    float fRadius = this->fRadius;
    float fExtent = fHeight * 0.5f;
    Vec3_000000014104FA80 tMax = { { fRadius, fExtent, fRadius } };
    Vec3_000000014104FA80 tMin = -tMax;
    pBox->Set(tMin, tMax);
}
