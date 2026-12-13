// 0x000000014105E090  lane 2r-djd1
// Writes an object's bounds as two corners built from its half-width (+0x60) and height (+0x64):
// (-w, 0, -w) and (w, h, w).
struct Vec3_14105E090
{
    float v[3];

    Vec3_14105E090() {}
    Vec3_14105E090(float x, float y, float z)
    {
        v[0] = x;
        v[1] = y;
        v[2] = z;
    }
};

struct Bounds_14105E090
{
    Vec3_14105E090 tMin;   // +0x00
    Vec3_14105E090 tMax;   // +0x0C
};

struct Object_14105E090
{
    char pad00[0x60];
    float fHalfWidth;      // +0x60
    float fHeight;         // +0x64
};

// 0x000000014105E090
void sub_000000014105E090(const Object_14105E090* pObject, Bounds_14105E090* pBounds)
{
    float fHalfWidth = pObject->fHalfWidth;
    float fHeight = pObject->fHeight;
    pBounds->tMin = Vec3_14105E090(-fHalfWidth, 0.0f, -fHalfWidth);
    pBounds->tMax = Vec3_14105E090(fHalfWidth, fHeight, fHalfWidth);
}
