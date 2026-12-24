struct Vec3_140FD9DC0
{
    float v[3];

    Vec3_140FD9DC0() {}
    Vec3_140FD9DC0(float x, float y, float z)
    {
        const float a[3] = { x, y, z };
        for (int i = 0; i < 3; ++i)
            v[i] = a[i];
    }
};

struct Bounds_140FD9DC0
{
    Vec3_140FD9DC0 tMin;                    // 0x00
    Vec3_140FD9DC0 tMax;                    // 0x0C
};

struct Object_140FD9DC0
{
    char unk0x00[0x60];
    float fHalfWidth;                       // 0x60
    float fHeight;                          // 0x64
};

// The object's bounds, from its half width and its height.
// 0x0000000140FD9DC0
void sub_0000000140FD9DC0(const Object_140FD9DC0* pObject, Bounds_140FD9DC0* pBounds)
{
    const float fHalfWidth = pObject->fHalfWidth;
    const Vec3_140FD9DC0 tMin(-fHalfWidth, 0.0f, -fHalfWidth);
    const Vec3_140FD9DC0 tMax(fHalfWidth, pObject->fHeight, fHalfWidth);
    pBounds->tMin = tMin;
    pBounds->tMax = tMax;
}
