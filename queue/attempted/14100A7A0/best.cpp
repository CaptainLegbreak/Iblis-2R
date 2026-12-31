#include <iso646.h>
#include <emmintrin.h>
template<class T> __forceinline void* KnownPtr(T* p) { return (void*)p; }
template<class T> __forceinline void* KnownPtr(T& r) { return (void*)&r; }
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_140774530
{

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
        // non-original: a flag word written back as it was read (no code is left of it), so that the caller reads its slots
        // and the empty value again after the call, as the original does at 0x14100A830 and 0x14100A83C.
        const_cast<TextBlock_140774530*>(pA)->nFlags = pA->nFlags;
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

template<class A0, class A1> __forceinline bool Call(A0&& a0, A1&& a1)
{
    return sub_0000000140774530(*(const Text_140774530*)KnownPtr(a0), *(const Text_140774530*)KnownPtr(a1));
}
}
extern int g_0000000141C48F60;   // 0x0000000141C48F60
extern int g_0000000141C49198;   // 0x0000000141C49198

unsigned int sub_00000001407762A0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407762A0

// The characters of a shared text; the top bit of the length says that they are elsewhere.
struct Block_14100A7A0
{
    char pad00[0x10];
    int nLength;                  // 0x10
    char pad14[0xC];
    char aText[8];                // 0x20

    __forceinline const char* Data() const
    {
        if (nLength < 0)
            return *(const char* const*)aText;
        return aText;
    }
    __forceinline unsigned int Length() const { return nLength & 0x3FFFFFFF; }
};
struct Name_14100A7A0
{
    const Block_14100A7A0* pShared;

    __forceinline const char* Data() const { const Block_14100A7A0* p = pShared; if (p) return p->Data(); return nullptr; }
    __forceinline unsigned int Length() const { const Block_14100A7A0* p = pShared; if (p) return p->Length(); return 0; }
    __forceinline unsigned int Hash() const { const unsigned int n = Length(); return sub_00000001407762A0(Data(), n, n); }
};
struct Text_140774530;
static __forceinline bool Ask_sub_0000000140774530(const Text_140774530& a0, const Text_140774530& a1) { return (bool)::Known_140774530::Call(a0, a1); }
__forceinline bool operator==(const Name_14100A7A0& a, const Name_14100A7A0& b)
{
    return Ask_sub_0000000140774530(reinterpret_cast<const Text_140774530&>(a), reinterpret_cast<const Text_140774530&>(b));
}
struct Slot_14100A7A0
{
    Name_14100A7A0 tKey;          // 0x00
    int nValue;                   // 0x08: negative when the slot holds nothing
    int n0C;
};
struct Index_14100A7A0
{
    int nIndex;
    __forceinline Index_14100A7A0() {}
    __forceinline Index_14100A7A0(int n) : nIndex(n) {}
};
struct Table_14100A7A0
{
    Slot_14100A7A0* pSlots;       // 0x00
    unsigned int nSize;           // 0x08

    __forceinline Index_14100A7A0 Probe(const Name_14100A7A0& tKey, unsigned int n) const;
    __forceinline unsigned int Probe2(const Name_14100A7A0& tKey, unsigned int n) const;
    __forceinline Index_14100A7A0 Get(unsigned int nAt) const;
    Index_14100A7A0 sub_000000014100A7A0(const Name_14100A7A0& tKey) const;
};

__forceinline Index_14100A7A0 Table_14100A7A0::Get(unsigned int nAt) const { if (pSlots[nAt].nValue < 0) return Index_14100A7A0(g_0000000141C48F60); return Index_14100A7A0(nAt); }
__forceinline Index_14100A7A0 Table_14100A7A0::Probe(const Name_14100A7A0& tKey, unsigned int n) const
{ unsigned int nStep = 0; unsigned int nAt = tKey.Hash(); const unsigned int nMask = n - 1; nAt = nMask & nAt; while (!(tKey == pSlots[nAt].tKey)) { const int nValue = pSlots[nAt].nValue; if (nValue < 0 and nValue == g_0000000141C49198) return Index_14100A7A0(g_0000000141C48F60); nAt = (nAt + ++nStep) & nMask; } if (pSlots[nAt].nValue >= 0) return Index_14100A7A0(nAt); return Index_14100A7A0(g_0000000141C48F60); }

// Finds the slot of a text in a table whose size is a power of two, stepping one further each time; an empty slot ends
// the search. Returns the slot's number, or the invalid one.
// 0x000000014100A7A0
Index_14100A7A0 Table_14100A7A0::sub_000000014100A7A0(const Name_14100A7A0& tKey) const
{
    const unsigned int n = nSize; if (n == 0) return Index_14100A7A0(g_0000000141C48F60); const Index_14100A7A0 t = Probe(tKey, n); return t;
}
