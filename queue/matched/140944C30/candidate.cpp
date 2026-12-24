#include <emmintrin.h>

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

// Compares n bytes, 16 at a time; pA is aligned.
inline bool EqualBytes_140774530(const char* pB, const char* pA, int n)
{
    if (pA == pB)
        return true;
    if (*pA != *pB)
        return false;
    const __m128i* pBlockA = (const __m128i*)pA;
    const __unaligned __m128i* pBlockB = (const __unaligned __m128i*)pB;
    while (n >= 16)
    {
        if (_mm_movemask_epi8(_mm_cmpeq_epi8(*pBlockA, *pBlockB)) != 0xFFFF)
            return false;
        n -= 16;
        ++pBlockA;
        ++pBlockB;
    }
    if (n == 0)
        return true;
    return ~(_mm_movemask_epi8(_mm_cmpeq_epi8(*pBlockA, *pBlockB)) | (0xFFFFFFFFu << n)) == 0;
}

// Tells whether two shared strings hold the same text; a missing one equals an empty one.
// 0x0000000140774530
static __declspec(noinline) bool sub_0000000140774530(const Text_140774530& tA, const Text_140774530& tB)
{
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

struct Properties_140944C30
{
    char pad000[0x58];
    int n58;                                  // 0x58
    char pad05C[0x90 - 0x5C];
    float f90;                                // 0x90
    bool b94;                                 // 0x94
    char pad095[0xA0 - 0x95];
    Text_140774530 tA0;                       // 0xA0
    char pad0A8[0xF0 - 0xA8];
    Text_140774530 tF0;                       // 0xF0
    Text_140774530 tF8;                       // 0xF8
    char pad100[0x110 - 0x100];
    int n110;                                 // 0x110
    char pad114[4];
    unsigned short n118;                      // 0x118

    bool operator==(const Properties_140944C30& tOther) const
    {
        return n58 == tOther.n58 && n110 == tOther.n110 && n118 == tOther.n118
            && sub_0000000140774530(tA0, tOther.tA0) && sub_0000000140774530(tF0, tOther.tF0) && sub_0000000140774530(tF8, tOther.tF8)
            && b94 == tOther.b94 && f90 == tOther.f90;
    }
};

// Tells whether two of these have the same numbers and texts.
// 0x0000000140944C30
bool sub_0000000140944C30(const Properties_140944C30& tA, const Properties_140944C30& tB)
{
    return tA == tB;
}
