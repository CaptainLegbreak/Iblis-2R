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


struct Settings_1409D4360
{
    char unk000[0x58];
    int mi058;               // 0x058
    char unk05C[0x44];
    Text_1407E5650 mt0A0;    // 0x0A0
    char unk0A8[0x48];
    Text_1407E5650 mt0F0;    // 0x0F0
    Text_1407E5650 mt0F8;    // 0x0F8
    char unk100[0xC];
    float mf10C;             // 0x10C
    int mi110;               // 0x110
    char unk114[0x4];
    unsigned char mb118;     // 0x118
    char unk119[0x7];
    Text_1407E5650 mt120;    // 0x120
    unsigned char mb128;     // 0x128
    unsigned char mb129;     // 0x129
    char unk12A[0x6];
    Text_1407E5650 mt130;    // 0x130
    unsigned char mb138;     // 0x138

    bool Equals(const Settings_1409D4360& tOther) const;
};

// Whether two of these settings records are the same, field by field.
// 0x00000001409D4360
bool Settings_1409D4360::Equals(const Settings_1409D4360& tOther) const
{
    return mi058 == tOther.mi058
        && mi110 == tOther.mi110
        && mb118 == tOther.mb118
        && sub_00000001407E5650(mt0A0, tOther.mt0A0)
        && sub_00000001407E5650(mt0F0, tOther.mt0F0)
        && sub_00000001407E5650(mt0F8, tOther.mt0F8)
        && sub_00000001407E5650(mt120, tOther.mt120)
        && mb128 == tOther.mb128
        && mb129 == tOther.mb129
        && sub_00000001407E5650(mt130, tOther.mt130)
        && mb138 == tOther.mb138
        && mf10C == tOther.mf10C;
}
