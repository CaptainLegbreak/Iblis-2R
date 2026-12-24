// Writes the box centred on the origin whose size is the object's extents: from minus half the extents to plus
// half the extents.
struct Vector3_140FEDA60
{
    float v[3];
};

inline Vector3_140FEDA60 operator*(const Vector3_140FEDA60& a, float f)
{
    Vector3_140FEDA60 r;
    for (int i = 0; i < 3; ++i)
        r.v[i] = a.v[i] * f;
    return r;
}

inline Vector3_140FEDA60 operator-(const Vector3_140FEDA60& a)
{
    Vector3_140FEDA60 r;
    for (int i = 0; i < 3; ++i)
        r.v[i] = -a.v[i];
    return r;
}

struct Box_140FEDA60
{
    Vector3_140FEDA60 tMin;          // 0x00
    Vector3_140FEDA60 tMax;          // 0x0C

    Box_140FEDA60(const Vector3_140FEDA60& tMinIn, const Vector3_140FEDA60& tMaxIn) : tMin(tMinIn), tMax(tMaxIn) {}
};

struct Object_140FEDA60
{
    char pad00[0x60];
    Vector3_140FEDA60 tExtents;      // 0x60

    void GetBounds(Box_140FEDA60* pBox) const;
};

// 0x0000000140FEDA60
void Object_140FEDA60::GetBounds(Box_140FEDA60* pBox) const
{
    Vector3_140FEDA60 tHalf, tMin;
    for (int i = 0; i < 3; ++i)
        tHalf.v[i] = tExtents.v[i] * 0.5f;
    for (int i = 0; i < 3; ++i)
        tMin.v[i] = -tHalf.v[i];
    pBox->tMin = tMin;
    pBox->tMax = tHalf;
}
