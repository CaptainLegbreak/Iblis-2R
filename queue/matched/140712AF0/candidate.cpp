// Distance (splatted into all four lanes) from an object's owner to its target, where the target's position comes
// from the world table for the target's type (1..9; type 3 and unknown types give zero).
#include <xmmintrin.h>

struct World_140712AF0
{
    char unk000[0x5F8];
    char* pOwners;                          // 0x5F8 (0x1C0 each, position at +0x70)
    char unk600[0x730 - 0x600];
    char* pType2;                           // 0x730 (0x110 each, position at +0x20)
    char unk738[0x760 - 0x738];
    char* pType4;                           // 0x760 (0x120 each, position at +0x10)
    char unk768[0x778 - 0x768];
    char* pType5;                           // 0x778 (0x1D0 each, position at +0x30)
    char unk780[0x790 - 0x780];
    char* pType6;                           // 0x790 (0x2E0 each, position at +0x30)
    char unk798[0x7A8 - 0x798];
    char* pType7;                           // 0x7A8 (0x310 each, position at +0x30)
    char unk7B0[0x7C0 - 0x7B0];
    char* pType8;                           // 0x7C0 (0x180 each, position at +0x20)
    char unk7C8[0x7D8 - 0x7C8];
    char* pType9;                           // 0x7D8 (0x200 each, position at +0x30)
};

struct Link_140712AF0
{
    char unk00[0xA4];
    char nTargetType;                       // 0xA4
    char unkA5[0xA8 - 0xA5];
    int nTarget;                            // 0xA8
    char unkAC[0xBC - 0xAC];
    int nOwner;                             // 0xBC
};

// 0x0000000140712AF0
__m128 sub_0000000140712AF0(Link_140712AF0* pLink, World_140712AF0* pWorld)
{
    const __m128 vOwner = _mm_loadu_ps((const float*)(pWorld->pOwners + pLink->nOwner * 0x1C0LL + 0x70));
    __m128 vTarget;
    switch (pLink->nTargetType)
    {
    case 1:
        vTarget = vOwner;
        break;
    case 2:
        vTarget = _mm_loadu_ps((const float*)(pWorld->pType2 + pLink->nTarget * 0x110LL + 0x20));
        break;
    case 4:
        vTarget = _mm_loadu_ps((const float*)(pWorld->pType4 + pLink->nTarget * 0x120LL + 0x10));
        break;
    case 5:
        vTarget = _mm_loadu_ps((const float*)(pWorld->pType5 + pLink->nTarget * 0x1D0LL + 0x30));
        break;
    case 6:
        vTarget = _mm_loadu_ps((const float*)(pWorld->pType6 + pLink->nTarget * 0x2E0LL + 0x30));
        break;
    case 7:
        vTarget = _mm_loadu_ps((const float*)(pWorld->pType7 + pLink->nTarget * 0x310LL + 0x30));
        break;
    case 8:
        vTarget = _mm_loadu_ps((const float*)(pWorld->pType8 + pLink->nTarget * 0x180LL + 0x20));
        break;
    case 9:
        vTarget = _mm_loadu_ps((const float*)(pWorld->pType9 + pLink->nTarget * 0x200LL + 0x30));
        break;
    default:
        return _mm_setzero_ps();
    }
    __m128 vDelta = _mm_sub_ps(vTarget, vOwner);
    vDelta = _mm_mul_ps(vDelta, vDelta);
    const __m128 vYZ = _mm_shuffle_ps(vDelta, vDelta, _MM_SHUFFLE(2, 1, 2, 1));
    const __m128 vLength = _mm_sqrt_ss(_mm_add_ss(_mm_add_ss(vDelta, vYZ), _mm_shuffle_ps(vYZ, vYZ, _MM_SHUFFLE(1, 1, 1, 1))));
    return _mm_shuffle_ps(vLength, vLength, 0);
}
