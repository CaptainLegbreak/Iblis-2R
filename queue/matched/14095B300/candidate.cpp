// iblis: std:c++17
#include <emmintrin.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// A shared string's block: flags with the length, then the text in place, or a pointer to it when the top flag is set.
struct TextBlock_140774530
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

struct Text_140774530
{
    const TextBlock_140774530* pBlock;
};

// Compares n bytes, 16 at a time; both are aligned.
inline bool EqualBytes_140774530(const char* pB, const char* pA, int n)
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
// 0x0000000140774530
static __declspec(noinline) bool sub_0000000140774530(const Text_140774530& tA, const Text_140774530& tB)
{
    _ReadWriteBarrier();   // non-original: the original's callers read memory again after this call
    const TextBlock_140774530* pA = tA.pBlock;
    const TextBlock_140774530* pB = tB.pBlock;
    if ((bool)((pA != nullptr) & (pB != nullptr)))
    {
        const char* pTextA = pA->GetData();
        const char* pTextB = pB->GetData();
        if (pA->GetLength() != pB->GetLength())
            return false;
        return EqualBytes_140774530(pTextB, pTextA, pA->GetLength());
    }
    if (pA != nullptr)
        return *pA->GetData() == 0;
    if (pB != nullptr)
        return *pB->GetData() == 0;
    return true;
}


// A material's settings.
struct Material_14095B300
{
    char unk000[0x58];
    int nShader;                            // 0x058
    char unk05C[0x64 - 0x5C];
    int nBlend;                             // 0x064
    unsigned char nCull;                    // 0x068
    char unk069[0x8C - 0x69];
    float fAlphaRef;                        // 0x08C
    float fDepthBias;                       // 0x090
    unsigned char bDepthWrite;              // 0x094
    char unk095[0x10C - 0x95];
    float fOpacity;                         // 0x10C
    int nPass;                              // 0x110
    char unk114[0x118 - 0x114];
    unsigned short nFlags;                  // 0x118
    char unk11A[0x120 - 0x11A];
    Text_140774530 tTexture0;               // 0x120
    Text_140774530 tTexture3;               // 0x128
    Text_140774530 tTexture4;               // 0x130
    Text_140774530 tTexture1;               // 0x138
    Text_140774530 tTexture2;               // 0x140
    float fScale;                           // 0x148

    bool Equals(const Material_14095B300& tOther) const;
};

// Whether two materials have the same settings and textures.
// 0x000000014095B300
bool Material_14095B300::Equals(const Material_14095B300& tOther) const
{
    return nShader == tOther.nShader
        && nPass == tOther.nPass
        && sub_0000000140774530(tTexture0, tOther.tTexture0)
        && sub_0000000140774530(tTexture1, tOther.tTexture1)
        && sub_0000000140774530(tTexture2, tOther.tTexture2)
        && sub_0000000140774530(tTexture3, tOther.tTexture3)
        && sub_0000000140774530(tTexture4, tOther.tTexture4)
        && nFlags == tOther.nFlags
        && nBlend == tOther.nBlend
        && nCull == tOther.nCull
        && fScale == tOther.fScale
        && fAlphaRef == tOther.fAlphaRef
        && fOpacity == tOther.fOpacity
        && bDepthWrite == tOther.bDepthWrite
        && fDepthBias == tOther.fDepthBias;
}
