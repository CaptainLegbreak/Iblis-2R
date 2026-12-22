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


struct Settings_1409BDFC0
{
    char unk000[0x58];
    int mi058;               // 0x058
    char unk05C[0x8];
    int mi064;               // 0x064
    unsigned char mb068;     // 0x068
    char unk069[0x23];
    float mf08C;             // 0x08C
    float mf090;             // 0x090
    unsigned char mb094;     // 0x094
    char unk095[0x1];
    unsigned char mb096;     // 0x096
    char unk097[0x9];
    Text_1407E5650 mt0A0;    // 0x0A0
    char unk0A8[0x48];
    Text_1407E5650 mt0F0;    // 0x0F0
    Text_1407E5650 mt0F8;    // 0x0F8
    char unk100[0x9];
    unsigned char mb109;     // 0x109
    char unk10A[0x2];
    float mf10C;             // 0x10C
    int mi110;               // 0x110
    char unk114[0x4];
    unsigned short mw118;    // 0x118
    char unk11A[0x6];
    Text_1407E5650 mt120;    // 0x120
    unsigned char mb128;     // 0x128
    char unk129[0x7];
    Text_1407E5650 mt130;    // 0x130
    unsigned char mb138;     // 0x138
    unsigned char mb139;     // 0x139
    char unk13A[0x6];
    Text_1407E5650 mt140;    // 0x140
    unsigned char mb148;     // 0x148
    unsigned char mb149;     // 0x149
    char unk14A[0x6];
    Text_1407E5650 mt150;    // 0x150
    unsigned char mb158;     // 0x158
    unsigned char mb159;     // 0x159
    char unk15A[0x6];
    Text_1407E5650 mt160;    // 0x160
    Text_1407E5650 mt168;    // 0x168
    Text_1407E5650 mt170;    // 0x170
    Text_1407E5650 mt178;    // 0x178
    unsigned char mb180;     // 0x180
    unsigned char mb181;     // 0x181
    char unk182[0xE];
    Text_1407E5650 mt190;    // 0x190
    Text_1407E5650 mt198;    // 0x198
    unsigned char mb1A0;     // 0x1A0
    unsigned char mb1A1;     // 0x1A1
    char unk1A2[0x2];
    float mf1A4;             // 0x1A4
    Text_1407E5650 mt1A8;    // 0x1A8
    unsigned char mb1B0;     // 0x1B0
    unsigned char mb1B1;     // 0x1B1
    unsigned char mb1B2;     // 0x1B2
    unsigned char mb1B3;     // 0x1B3
    unsigned char mb1B4;     // 0x1B4
    char unk1B5[0x1];
    unsigned char mb1B6;     // 0x1B6
    char unk1B7[0x1];
    float mf1B8;             // 0x1B8

    bool Equals(const Settings_1409BDFC0& tOther) const;
};

// Whether two of these settings records are the same, field by field.
// 0x00000001409BDFC0
bool Settings_1409BDFC0::Equals(const Settings_1409BDFC0& tOther) const
{
    return mi058 == tOther.mi058
        && mi110 == tOther.mi110
        && sub_00000001407E5650(mt120, tOther.mt120)
        && mb128 == tOther.mb128
        && sub_00000001407E5650(mt130, tOther.mt130)
        && mb138 == tOther.mb138
        && mb139 == tOther.mb139
        && sub_00000001407E5650(mt140, tOther.mt140)
        && mb149 == tOther.mb149
        && mb148 == tOther.mb148
        && mb1B2 == tOther.mb1B2
        && sub_00000001407E5650(mt150, tOther.mt150)
        && mb159 == tOther.mb159
        && mb158 == tOther.mb158
        && mb1B3 == tOther.mb1B3
        && sub_00000001407E5650(mt160, tOther.mt160)
        && sub_00000001407E5650(mt168, tOther.mt168)
        && sub_00000001407E5650(mt170, tOther.mt170)
        && sub_00000001407E5650(mt178, tOther.mt178)
        && mb180 == tOther.mb180
        && mb181 == tOther.mb181
        && mw118 == tOther.mw118
        && mi064 == tOther.mi064
        && mb068 == tOther.mb068
        && mf1A4 == tOther.mf1A4
        && mb1B4 == tOther.mb1B4
        && sub_00000001407E5650(mt0A0, tOther.mt0A0)
        && sub_00000001407E5650(mt190, tOther.mt190)
        && sub_00000001407E5650(mt0F0, tOther.mt0F0)
        && sub_00000001407E5650(mt0F8, tOther.mt0F8)
        && mb109 == tOther.mb109
        && sub_00000001407E5650(mt1A8, tOther.mt1A8)
        && mf08C == tOther.mf08C
        && mf10C == tOther.mf10C
        && mb094 == tOther.mb094
        && mf090 == tOther.mf090
        && sub_00000001407E5650(mt198, tOther.mt198)
        && mb1B0 == tOther.mb1B0
        && mb1B1 == tOther.mb1B1
        && mb1A0 == tOther.mb1A0
        && mb1A1 == tOther.mb1A1
        && mb1B6 == tOther.mb1B6
        && mf1B8 == tOther.mf1B8
        && mb096 == tOther.mb096;
}
