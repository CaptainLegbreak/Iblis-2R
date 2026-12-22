union __declspec(intrin_type) __declspec(align(16)) __m128
{
    float m128_f32[4];
};

extern "C" __m128 _mm_loadu_ps(const float* p);
extern "C" __m128 _mm_sub_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_mul_ps(__m128 a, __m128 b);
extern "C" __m128 _mm_add_ss(__m128 a, __m128 b);
extern "C" __m128 _mm_sqrt_ss(__m128 a);
extern "C" __m128 _mm_shuffle_ps(__m128 a, __m128 b, unsigned int imm);
extern "C" float _mm_cvtss_f32(__m128 tValue);

struct Sphere_140765CF0
{
    char pad0[0x10];
    float fRadius;                          // 0x10
    char pad14[0xC];
};

struct Capsule_140765CF0
{
    __m128 tStart;                          // 0x00
    float aEnd[4];                          // 0x10
    float fRadius;                          // 0x20
    char pad24[0xC];
};

struct Box_140765CF0
{
    char pad0[0x3C];
    float fVolume;                          // 0x3C
    char pad40[0x10];
};

struct Shapes_140765CF0
{
    char pad0[0x640];
    Sphere_140765CF0* pSpheres;             // 0x640
    char pad648[0x658 - 0x648];
    Capsule_140765CF0* pCapsules;           // 0x658
    char pad660[0x670 - 0x660];
    Box_140765CF0* pBoxes;                  // 0x670
};

struct ShapeRef_140765CF0
{
    char pad0[0x20];
    char nType;                             // 0x20
    char pad21[3];
    int nIndex;                             // 0x24
};

// Volume of the referenced shape: a sphere (4/3 pi r^3), a capsule (pi r^2 length + 4/3 pi r^3) or a box's stored
// volume; 0 for any other type.
// 0x0000000140765CF0
float sub_0000000140765CF0(const ShapeRef_140765CF0* pRef, const Shapes_140765CF0* pShapes)
{
    switch (pRef->nType)
    {
        case 0:
        {
            float r = pShapes->pSpheres[pRef->nIndex].fRadius;
            return r * 4.1887903f * r * r;
        }
        case 1:
        {
            const Capsule_140765CF0* pCapsule = &pShapes->pCapsules[pRef->nIndex];
            float r = pCapsule->fRadius;
            __m128 d = _mm_sub_ps(_mm_loadu_ps(pCapsule->aEnd), pCapsule->tStart);
            __m128 d2 = _mm_mul_ps(d, d);
            __m128 yz = _mm_shuffle_ps(d2, d2, 0x99);
            __m128 s = _mm_add_ss(d2, yz);
            s = _mm_add_ss(s, _mm_shuffle_ps(yz, yz, 0x55));
            float fLength = _mm_cvtss_f32(_mm_sqrt_ss(s));
            auto value = r * 4.1887903f;
            return value * r * r + r * 3.1415927f * r * fLength;
        }
        case 2:
        return pShapes->pBoxes[pRef->nIndex].fVolume;
    }
    return 0.0f;
}
