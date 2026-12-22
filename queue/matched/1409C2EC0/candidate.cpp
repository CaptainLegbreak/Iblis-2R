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


// Another material kind's settings.
struct Material_1409C2EC0
{
    char unk000[0x58];
    int nShader;                            // 0x058
    char unk05C[0xA0 - 0x5C];
    Text_1407E5650 tName;                   // 0x0A0
    char unk0A8[0xF0 - 0xA8];
    Text_1407E5650 tTexture5;               // 0x0F0
    Text_1407E5650 tTexture6;               // 0x0F8
    char unk100[0x10C - 0x100];
    float fOpacity;                         // 0x10C
    int nPass;                              // 0x110
    char unk114[0x118 - 0x114];
    unsigned short nFlags;                  // 0x118
    char unk11A[0x120 - 0x11A];
    Text_1407E5650 tTexture0;               // 0x120
    Text_1407E5650 tTexture1;               // 0x128
    Text_1407E5650 tTexture2;               // 0x130
    Text_1407E5650 tTexture3;               // 0x138
    char unk140[0x14C - 0x140];
    float fScale;                           // 0x14C
    unsigned char bAdditive;                // 0x150
    char unk151[3];
    float fIntensity;                       // 0x154

    bool Equals(const Material_1409C2EC0& tOther) const;
};

// Whether two materials of this kind have the same settings and textures.
// 0x00000001409C2EC0
bool Material_1409C2EC0::Equals(const Material_1409C2EC0& tOther) const
{
    return nShader == tOther.nShader
        && nPass == tOther.nPass
        && nFlags == tOther.nFlags
        && sub_00000001407E5650(tName, tOther.tName)
        && sub_00000001407E5650(tTexture0, tOther.tTexture0)
        && sub_00000001407E5650(tTexture1, tOther.tTexture1)
        && sub_00000001407E5650(tTexture2, tOther.tTexture2)
        && sub_00000001407E5650(tTexture3, tOther.tTexture3)
        && sub_00000001407E5650(tTexture5, tOther.tTexture5)
        && sub_00000001407E5650(tTexture6, tOther.tTexture6)
        && fScale == tOther.fScale
        && fOpacity == tOther.fOpacity
        && bAdditive == tOther.bAdditive
        && fIntensity == tOther.fIntensity;
}
