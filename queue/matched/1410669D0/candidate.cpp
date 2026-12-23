#include <xmmintrin.h>
inline void Swap_1410669D0(float& a, float& b)
{
    const float f = a;
    a = b;
    b = f;
}
struct alignas(16) AlignedMatrix_141064AC0
{
    float a[16];
};
struct Matrix_141064AC0
{
    float a[16];
};
extern const AlignedMatrix_141064AC0 g_0000000142091C90;   // 0x0000000142091C90
// iblis: differs only the identity matrix the default store opens with is read here, 16 bytes at a time


struct Box_1410669D0;

// Four floats at once.
struct Float4_1410669D0
{
    __m128 m;
    __forceinline Float4_1410669D0(__m128 v) : m(v) {}
};
__forceinline void Store_1410669D0(float* p, Float4_1410669D0 v) { _mm_storeu_ps(p, v.m); }
// The counts of a shared object. Other code changes them with locked instructions.
struct RefCounts_1410669D0
{
    long volatile nRefs;
    long volatile nWeakRefs;

    __forceinline RefCounts_1410669D0() : nRefs(0), nWeakRefs(0) {}
};
// A shape that particles are sampled from. Slot 0 stands for the compiler's deleting destructor.
struct Shape_1410669D0 : RefCounts_1410669D0   // vtable 0x00000001417BC650
{
    virtual void* Destroy(unsigned int nFlags);   // 0x000000014104F9B0
    virtual float GetVolume() const;   // 0x000000014107BF10
    virtual float GetArea() const;   // 0x000000014107BF10
    virtual void GetBounds(Box_1410669D0* pBox) const = 0;
    virtual void Slot4();   // 0x000000014107BE80
    virtual bool Slot5();   // 0x0000000140174200
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;

    int nType;                   // 0x10
    unsigned int nFlags;         // 0x14
    float fWeight;               // 0x18
    Matrix_141064AC0 tTransform; // 0x1C

    __forceinline Shape_1410669D0(int nTypeIn)
    {
        nType = nTypeIn;
        nFlags = 0x30003;
        fWeight = 1.0f;
        Store_1410669D0(tTransform.a + 0, Float4_1410669D0(_mm_load_ps(g_0000000142091C90.a + 0)));
        Store_1410669D0(tTransform.a + 4, Float4_1410669D0(_mm_load_ps(g_0000000142091C90.a + 4)));
        Store_1410669D0(tTransform.a + 8, Float4_1410669D0(_mm_load_ps(g_0000000142091C90.a + 8)));
        Store_1410669D0(tTransform.a + 12, Float4_1410669D0(_mm_load_ps(g_0000000142091C90.a + 12)));
    }
};
extern "C" int __cdecl _purecall();   // 0x000000014156F44C
// iblis: differs the compiler declares it this way itself

struct Capsule_1410669D0 : Shape_1410669D0   // vtable 0x00000001417BC488
{
    void* Destroy(unsigned int nFlags) override;   // 0x000000014104F9B0
    float GetVolume() const override;   // 0x0000000141066A60
    float GetArea() const override;   // 0x0000000141066AE0
    void GetBounds(Box_1410669D0* pBox) const override;   // 0x0000000141066B30
    void Slot4() override;   // 0x000000014107BE80
    bool Slot5() override;   // 0x0000000140174200
    void Slot6() override;   // 0x0000000141066BB0
    void Slot7() override;   // 0x0000000141066D50

    float fRadius;        // 0x60
    float fHeight;        // 0x64
    float fInnerRadius;   // 0x68

    Capsule_1410669D0(float fRadiusIn, float fHeightIn, float fInnerRadiusIn);
};

// A capsule, or a hollow one when the inner radius is not zero: weight 1, identity transform, the larger radius first.
// 0x00000001410669D0
Capsule_1410669D0::Capsule_1410669D0(float fRadiusIn, float fHeightIn, float fInnerRadiusIn)
    : Shape_1410669D0(4), fRadius(fRadiusIn), fHeight(fHeightIn), fInnerRadius(fInnerRadiusIn)
{
    if (fInnerRadius > fRadius)
        Swap_1410669D0(fInnerRadius, fRadius);
}
