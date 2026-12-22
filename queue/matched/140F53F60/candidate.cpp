// iblis: std:c++17
// iblis: fp:fast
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


struct Pair_140F53F60
{
    int nFirst;                             // 0x00
    int nSecond;                            // 0x04
    int nThird;                             // 0x08 (not compared)
};

struct Record_140F53F60
{
    int nType;                              // 0x00
    char pad04[0x08 - 0x04];
    Text_1407E5650 tKey;                    // 0x08
    float fValue;                           // 0x10
    char pad14[0x20 - 0x14];
    Pair_140F53F60* pPairs;                 // 0x20
    unsigned int nPairs;                    // 0x28
};

// Compares two records: type, key, value and every pair (first two fields).
// 0x0000000140F53F60
bool sub_0000000140F53F60(const Record_140F53F60* pLeft, const Record_140F53F60* pRight)
{
    if (pRight->nType != pLeft->nType)
        return false;
    if (!sub_00000001407E5650(pLeft->tKey, pRight->tKey))
        return false;
    if (pLeft->fValue != pRight->fValue)
        return false;
    if (pLeft->nPairs != pRight->nPairs)
        return false;
    unsigned int i = 0;
    if (pLeft->nPairs)
    {
        const Pair_140F53F60* pRightPairs = pRight->pPairs;
        const Pair_140F53F60* pLeftPairs = pLeft->pPairs;
        do
        {
            if (pRightPairs[i].nFirst != pLeftPairs[i].nFirst)
                return false;
            if (pLeftPairs[i].nSecond != pRightPairs[i].nSecond)
                return false;
        } while (++i < pLeft->nPairs);
    }
    return true;
}
