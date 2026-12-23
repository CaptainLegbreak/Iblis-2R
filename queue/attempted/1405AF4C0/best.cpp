#include <emmintrin.h>

struct Matrix_1405AF4C0
{
    __m128 r0, r1, r2, r3;
};
struct First_1405AF4C0
{
    float aLocal[16];                           // 0x00
    float aWorld[16];                           // 0x40
    float aPrevious[16];                        // 0x80
    unsigned int nParent;                       // 0xC0
    char unk0xC4[0xC];

    void SetLocal(const Matrix_1405AF4C0& tMatrix)
    {
        *(Matrix_1405AF4C0*)aLocal = tMatrix;
        if ((nParent & 0xFFFFF) == 0xFFFFF)
        {
            struct Copy { float a[16]; };
            *(Copy*)aPrevious = *(const Copy*)aWorld;
            *(Matrix_1405AF4C0*)aWorld = tMatrix;
        }
    }
};
// A move from one place to another.
struct __declspec(align(16)) Second_1405AF4C0
{
    __m128 vTo;                                 // 0x00
    __m128 vFrom;                               // 0x10
    float fDuration;                            // 0x20
    float fElapsed;                             // 0x24
};
struct Pack_1405AF4C0
{
    Second_1405AF4C0* pSecond;                        // 0x00
    First_1405AF4C0* pFirst;                          // 0x08
    unsigned int nEntity;                       // 0x10
};
struct Registry_1408342B0;
void sub_000000014058EE40(Registry_1408342B0* pRegistry, unsigned int nEntity);   // 0x000000014058EE40

inline float Min_1405AF4C0(float a, float b) { return a < b ? a : b; }

struct Visit_1405AF4C0
{
    float fStep;                                // 0x00
    Registry_1408342B0** ppRegistry;            // 0x08

    void Step(const Pack_1405AF4C0& tPack) const;
};

// Moves an object along its way by a step; the move is taken off the object at its end.
// 0x00000001405AF4C0
void Visit_1405AF4C0::Step(const Pack_1405AF4C0& tPack) const
{
    Second_1405AF4C0& tMove = *tPack.pSecond;
    First_1405AF4C0& tObject = *tPack.pFirst;
    const unsigned int nEntity = tPack.nEntity;
    tMove.fElapsed += fStep;
    const float fPart = Min_1405AF4C0(tMove.fElapsed / tMove.fDuration, 1.0f);
    Matrix_1405AF4C0 tMatrix = *(const Matrix_1405AF4C0*)tObject.aLocal;
    tMatrix.r3 = _mm_add_ps(_mm_mul_ps(_mm_set1_ps(1.0f - fPart), tMove.vFrom), _mm_mul_ps(_mm_set1_ps(fPart), tMove.vTo));
    tObject.SetLocal(tMatrix);
    if (tMove.fElapsed >= tMove.fDuration)
        sub_000000014058EE40(*ppRegistry, nEntity);
}
