// Writes the box centred on the origin whose size is the object's extents: from minus half the extents to plus
// half the extents.
struct Vector3_141071D30
{
    float v[3];
};

inline Vector3_141071D30 operator*(const Vector3_141071D30& a, float f)
{
    Vector3_141071D30 r;
    for (int i = 0; i < 3; ++i)
        r.v[i] = a.v[i] * f;
    return r;
}

inline Vector3_141071D30 operator-(const Vector3_141071D30& a)
{
    Vector3_141071D30 r;
    for (int i = 0; i < 3; ++i)
        r.v[i] = -a.v[i];
    return r;
}

struct Box_141071D30
{
    Vector3_141071D30 tMin;          // 0x00
    Vector3_141071D30 tMax;          // 0x0C

    Box_141071D30(const Vector3_141071D30& tMinIn, const Vector3_141071D30& tMaxIn) : tMin(tMinIn), tMax(tMaxIn) {}
};

struct Object_141071D30
{
    char pad00[0x60];
    Vector3_141071D30 tExtents;      // 0x60

    void GetBounds(Box_141071D30* pBox) const;
};

// 0x0000000141071D30
void Object_141071D30::GetBounds(Box_141071D30* pBox) const
{
    Vector3_141071D30 tHalf, tMin;
    for (int i = 0; i < 3; ++i)
        tHalf.v[i] = tExtents.v[i] * 0.5f;
    for (int i = 0; i < 3; ++i)
        tMin.v[i] = -tHalf.v[i];
    pBox->tMin = tMin;
    pBox->tMax = tHalf;
}
