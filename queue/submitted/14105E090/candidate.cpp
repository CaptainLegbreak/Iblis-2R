struct Vec3_14105E090
{
    float v[3];

    Vec3_14105E090() {}
    Vec3_14105E090(float x, float y, float z)
    {
        const float a[3] = { x, y, z };
        for (int i = 0; i < 3; ++i)
            v[i] = a[i];
    }
};

struct Bounds_14105E090
{
    Vec3_14105E090 tMin;                    // 0x00
    Vec3_14105E090 tMax;                    // 0x0C
};

struct Object_14105E090
{
    char unk0x00[0x60];
    float fHalfWidth;                       // 0x60
    float fHeight;                          // 0x64
};

// The object's bounds, from its half width and its height.
// 0x000000014105E090
void sub_000000014105E090(const Object_14105E090* pObject, Bounds_14105E090* pBounds)
{
    const float fHalfWidth = pObject->fHalfWidth;
    const Vec3_14105E090 tMin(-fHalfWidth, 0.0f, -fHalfWidth);
    const Vec3_14105E090 tMax(fHalfWidth, pObject->fHeight, fHalfWidth);
    pBounds->tMin = tMin;
    pBounds->tMax = tMax;
}
