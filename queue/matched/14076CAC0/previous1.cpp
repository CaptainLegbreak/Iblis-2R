#include <xmmintrin.h>

struct Body_14076CAC0
{
    char unk0x000[0x198];
    unsigned short nGeneration;     // 0x198
    char unk0x19A[0x1C0 - 0x19A];
};

struct World_14076CAC0
{
    char unk0x000[0x4CC];
    volatile int nLocked;           // 0x4CC (read once, as the image loads and tests it)
    char unk0x4D0[0x5F8 - 0x4D0];
    Body_14076CAC0* pBodies;        // 0x5F8
};

struct Item;   // a world, as the verified 0x140766BC0 unit names the table's type
extern Item** g_00000001419966F8;   // 0x00000001419966F8
// The float exponent mask, four lanes.
extern const __m128 g_0000000141659BD0;   // 0x0000000141659BD0
// The invalid handle.
extern const unsigned long long g_0000000141659C88;   // 0x0000000141659C88

int sub_0000000140768D80(World_14076CAC0* pWorld);   // 0x0000000140768D80

struct BodyDesc_14076CAC0
{
    __m128 vPosition;               // 0x00 (w unused)
    __m128 vRotation;               // 0x10
};

// Adds a body to world nWorld when its position and rotation are finite and the rotation is not zero; returns its
// handle (world, generation, slot), or the invalid handle.
// 0x000000014076CAC0
unsigned long long sub_000000014076CAC0(unsigned short nWorld, const BodyDesc_14076CAC0* pDesc)
{
    if (2048 > nWorld)
    {
        if (World_14076CAC0* pWorld = reinterpret_cast<World_14076CAC0*>(g_00000001419966F8[nWorld]))
        {
            const __m128 vMask = g_0000000141659BD0;
            if (!(_mm_movemask_ps(_mm_cmpeq_ps(_mm_and_ps(vMask, pDesc->vPosition), vMask)) & 7))
            {
                const __m128 vRotation = _mm_loadu_ps(reinterpret_cast<const float*>(&pDesc->vRotation));
                if (!_mm_movemask_ps(_mm_cmpeq_ps(_mm_and_ps(vRotation, vMask), vMask)))
                {
                    __m128 vSquares = _mm_mul_ps(vRotation, vRotation);
                    vSquares = _mm_add_ps(vSquares, _mm_shuffle_ps(vSquares, vSquares, 0xB1));
                    vSquares = _mm_add_ps(_mm_shuffle_ps(vSquares, vSquares, 0x4E), vSquares);
                    if (_mm_cvtss_f32(vSquares) > 1.1754943508222875e-35f && !pWorld->nLocked)
                    {
                        const int nSlot = sub_0000000140768D80(pWorld);
                        if (nSlot != -1)
                            return (((unsigned long long)nWorld << 16 | pWorld->pBodies[nSlot].nGeneration) << 32) | (unsigned int)nSlot;
                    }
                }
            }
        }
    }
    return g_0000000141659C88;
}
