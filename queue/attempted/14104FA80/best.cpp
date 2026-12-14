// 0x000000014104FA80: builds the bounding box around the origin from the radius and the half height.

struct Vector_14104FA80
{
    float v[3];
};

struct Box_14104FA80
{
    Vector_14104FA80 tMin;                  // 0x00
    Vector_14104FA80 tMax;                  // 0x0C
};

struct Shape_14104FA80
{
    char unk0x00[0x60];
    float fRadius;                          // 0x60
    float fHeight;                          // 0x64
};

// 0x000000014104FA80
void sub_000000014104FA80(Shape_14104FA80* pThis, Box_14104FA80* pBox)
{
    float fRadius = pThis->fRadius;
    float fHalfHeight = pThis->fHeight * 0.5f;
    Vector_14104FA80 tMin = { -fRadius, -fHalfHeight, -fRadius };
    Vector_14104FA80 tMax = { fRadius, fHalfHeight, fRadius };
    pBox->tMin = tMin;
    pBox->tMax = tMax;
}
