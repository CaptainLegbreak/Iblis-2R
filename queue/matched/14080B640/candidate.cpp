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

struct Writer_140817440;
void sub_0000000140817440(const char* pText, Writer_140817440* pWriter);   // 0x0000000140817440

// An index into an array; a search that finds nothing returns the shared invalid one.
struct Index_14080B640
{
    unsigned int nValue;
};
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is an index object, not a plain int

struct Row_14080B640
{
    const char* pName;                      // 0x00
    Text_1407E5650 tKey;                    // 0x08
};

struct Rows_14080B640
{
    Row_14080B640* pRows;                   // 0x00
    unsigned int nRows;                     // 0x08

    __forceinline const Text_1407E5650& Key(unsigned int nIndex) const { return pRows[nIndex].tKey; }
};

struct Self_14080B640
{
    void* p00;                              // 0x00
    Writer_140817440* pWriter;              // 0x08
};

__forceinline Index_14080B640 Find_14080B640(const Rows_14080B640& tRows, const Text_1407E5650& tKey)
{
    for (unsigned int i = 0; i < tRows.nRows; ++i)
        if (sub_00000001407E5650(tRows.Key(i), tKey))
            return Index_14080B640{i};
    return (*(Index_14080B640*)&g_0000000141D38140);
}

// Finds the row with this key; when there is one, hands its name to the writer.
// 0x000000014080B640
bool sub_000000014080B640(Self_14080B640* pSelf, const Text_1407E5650& tKey, const Rows_14080B640& tRows)
{
    Index_14080B640 tIndex = Find_14080B640(tRows, tKey);
    if (tIndex.nValue == (*(Index_14080B640*)&g_0000000141D38140).nValue)
        return false;
    sub_0000000140817440(tRows.pRows[tIndex.nValue].pName, pSelf->pWriter);
    return true;
}
