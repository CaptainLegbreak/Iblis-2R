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


extern int g_0000000141D38140;   // 0x0000000141D38140

struct Entry_140EF09F0
{
    int nA;                                 // 0x00
    int nB;                                 // 0x04 (not compared)
    int nC;                                 // 0x08
};

struct Record_140EF09F0
{
    char pad00[0x10];
    Entry_140EF09F0* pEntries;              // 0x10
    unsigned int nEntries;                  // 0x18
    char pad1C[0x26 - 0x1C];
    unsigned char nKind;                    // 0x26
    char pad27;
    int nValue;                             // 0x28
    float fWeight;                          // 0x2C
    char pad30[0x40 - 0x30];
    Text_1407E5650 tName;                   // 0x40
    char pad48[0x4C - 0x48];
    int nIndex;                             // 0x4C
};

// Compares two records: name, whether each has an index, kind, value, weight and every entry.
// 0x0000000140EF09F0
bool sub_0000000140EF09F0(const Record_140EF09F0* pLeft, const Record_140EF09F0* pRight)
{
    if (!sub_00000001407E5650(pLeft->tName, pRight->tName))
        return false;
    const bool bLeftIndexed = pLeft->nIndex != g_0000000141D38140;
    const bool bRightIndexed = pRight->nIndex != g_0000000141D38140;
    if (bLeftIndexed != bRightIndexed)
        return false;
    if (pLeft->nKind != pRight->nKind)
        return false;
    if (pLeft->nValue != pRight->nValue)
        return false;
    if (pLeft->fWeight != pRight->fWeight)
        return false;
    if (pLeft->nEntries != pRight->nEntries)
        return false;
    unsigned int i = 0;
    if (pLeft->nEntries)
    {
        const Entry_140EF09F0* pLeftEntries = pLeft->pEntries;
        const Entry_140EF09F0* pRightEntries = pRight->pEntries;
        do
        {
            if (pRightEntries[i].nC != pLeftEntries[i].nC)
                return false;
            if (pLeftEntries[i].nA != pRightEntries[i].nA)
                return false;
        } while (++i < pLeft->nEntries);
    }
    return true;
}
