// iblis: std:c++17
#include <emmintrin.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// A shared string's block: flags with the length, then the text in place, or a pointer to it when the top flag is set.
struct TextBlock_1407E5650
{
    unsigned char aHeader[16];                // 0x00
    unsigned int nFlags;                      // 0x10, length in the low 30 bits
    unsigned char pad14[12];
    union                                     // 0x20
    {
        const char* pExternal;
        char aStorage[16];
    };

    int GetLength() const { return nFlags & 0x3FFFFFFF; }
    const char* GetData() const
    {
        const char* pText = aStorage;
        if (nFlags & 0x80000000)
            pText = pExternal;
        return pText;
    }
};

struct Text_1407E5650
{
    const TextBlock_1407E5650* pBlock;
};

// Compares n bytes, 16 at a time; both are aligned.
inline bool EqualBytes_1407E5650(const char* pB, const char* pA, int n)
{
    if (pA == pB)
        return true;
    if (*pA != *pB)
        return false;
    const __m128i* pBlockA = (const __m128i*)pA;
    const __m128i* pBlockB = (const __m128i*)pB;
    while (n >= 16)
    {
        if (_mm_movemask_epi8(_mm_cmpeq_epi8(_mm_load_si128(pBlockA), _mm_load_si128(pBlockB))) != 0xFFFF)
            return false;
        n -= 16;
        ++pBlockA;
        ++pBlockB;
    }
    if (n == 0)
        return true;
    return ~(_mm_movemask_epi8(_mm_cmpeq_epi8(_mm_load_si128(pBlockA), _mm_load_si128(pBlockB))) | (0xFFFFFFFFu << n)) == 0;
}

// Tells whether two shared strings hold the same text; a missing one equals an empty one.
// 0x00000001407E5650
static __declspec(noinline) bool sub_00000001407E5650(const Text_1407E5650& tA, const Text_1407E5650& tB)
{
    _ReadWriteBarrier();   // non-original: the original's callers read memory again after this call
    const TextBlock_1407E5650* pA = tA.pBlock;
    const TextBlock_1407E5650* pB = tB.pBlock;
    if ((bool)((pA != nullptr) & (pB != nullptr)))
    {
        const char* pTextA = pA->GetData();
        const char* pTextB = pB->GetData();
        if (pA->GetLength() != pB->GetLength())
            return false;
        return EqualBytes_1407E5650(pTextB, pTextA, pA->GetLength());
    }
    if (pA != nullptr)
        return *pA->GetData() == 0;
    if (pB != nullptr)
        return *pB->GetData() == 0;
    return true;
}


struct Settings_1409B0B60
{
    char unk000[0x58];
    int mi058;               // 0x058
    char unk05C[0x8];
    int mi064;               // 0x064
    unsigned char mb068;     // 0x068
    char unk069[0x23];
    float mf08C;             // 0x08C
    char unk090[0x7C];
    float mf10C;             // 0x10C
    int mi110;               // 0x110
    char unk114[0x4];
    unsigned short mw118;    // 0x118
    char unk11A[0x6];
    Text_1407E5650 mt120;    // 0x120
    unsigned char mb128;     // 0x128
    char unk129[0x7];
    Text_1407E5650 mt130;    // 0x130
    Text_1407E5650 mt138;    // 0x138
    Text_1407E5650 mt140;    // 0x140
    unsigned char mb148;     // 0x148
    char unk149[0x7];
    Text_1407E5650 mt150;    // 0x150
    Text_1407E5650 mt158;    // 0x158
    Text_1407E5650 mt160;    // 0x160
    Text_1407E5650 mt168;    // 0x168
    unsigned char mb170;     // 0x170
    unsigned char mb171;     // 0x171
    char unk172[0x6];
    Text_1407E5650 mt178;    // 0x178
    char unk180[0x10];
    Text_1407E5650 mt190;    // 0x190
    unsigned char mb198;     // 0x198
    unsigned char mb199;     // 0x199
    unsigned char mb19A;     // 0x19A
    unsigned char mb19B;     // 0x19B

    bool Equals(const Settings_1409B0B60& tOther) const;
};

// Whether two of these settings records are the same, field by field.
// 0x00000001409B0B60
bool Settings_1409B0B60::Equals(const Settings_1409B0B60& tOther) const
{
    return mi058 == tOther.mi058
        && mi110 == tOther.mi110
        && sub_00000001407E5650(mt130, tOther.mt130)
        && sub_00000001407E5650(mt138, tOther.mt138)
        && sub_00000001407E5650(mt140, tOther.mt140)
        && mb148 == tOther.mb148
        && mw118 == tOther.mw118
        && mi064 == tOther.mi064
        && mb068 == tOther.mb068
        && sub_00000001407E5650(mt150, tOther.mt150)
        && sub_00000001407E5650(mt158, tOther.mt158)
        && sub_00000001407E5650(mt168, tOther.mt168)
        && sub_00000001407E5650(mt160, tOther.mt160)
        && sub_00000001407E5650(mt178, tOther.mt178)
        && sub_00000001407E5650(mt120, tOther.mt120)
        && mb128 == tOther.mb128
        && mb170 == tOther.mb170
        && mb171 == tOther.mb171
        && mf08C == tOther.mf08C
        && mf10C == tOther.mf10C
        && sub_00000001407E5650(mt190, tOther.mt190)
        && mb199 == tOther.mb199
        && mb19A == tOther.mb19A
        && mb198 == tOther.mb198
        && mb19B == tOther.mb19B;
}
