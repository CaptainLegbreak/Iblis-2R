// iblis: std:c++17
#include <intrin.h>
#include <atomic>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void Free_140772C10(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}
// The characters of a shared text, after their count and length.
struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    std::atomic<int> nRefs;                 // 0x08
    int n0C;                                // 0x0C
    unsigned int nLength : 30;              // 0x10
    unsigned int bUnknown : 1;
    unsigned int bElsewhere : 1;            // the characters are in a block of their own
    int n14;
    unsigned int nCapacity;                 // 0x18: the size of that block
    int n1C;
    char aText[16];                         // 0x20: the characters, or the address of them

    __forceinline char* Data()
    {
        char* sz = aText;
        if (!bElsewhere)
            return sz;
        return *(char**)sz;
    }
    __forceinline void AddRef() { ++nRefs; }
    __forceinline void Release()
    {
        if (nRefs-- == 1)
        {
            Destroy(0);
            Free_140772C10(this);
        }
    }
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
__declspec(noalias) void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780
struct Ref_140772C10 : SharedRef_00000001405A5060
{
    __forceinline Ref_140772C10() { pShared = nullptr; }
    __forceinline Ref_140772C10(const Ref_140772C10& t) { pShared = t.pShared; if (pShared) pShared->AddRef(); }
    __forceinline Ref_140772C10(Ref_140772C10&& t) { pShared = t.pShared; t.pShared = nullptr; }
    __forceinline void Leave()
    {
        if (pShared && pShared->nRefs-- == 1)
        {
            Shared_00000001405A5060* const p = pShared;
            p->Destroy(0);
            Free_140772C10(p);
        }
    }
    __forceinline Ref_140772C10& operator=(Ref_140772C10&& t)
    {
        Shared_00000001405A5060* const pOld = pShared;
        pShared = t.pShared;
        t.pShared = pOld;
        sub_00000001405AD780(&t, nullptr);
        return *this;
    }
    __forceinline ~Ref_140772C10() { Leave(); }
};

extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
Ref_140772C10* sub_0000000140773860(Ref_140772C10* pOut, const char* pText, unsigned int nLength);   // 0x0000000140773860
// iblis: differs it returns the text it fills, and the original reads that returned address right after the call
__declspec(noalias) void sub_0000000140773F70(SharedRef_00000001405A5060* pRef, const char* pText, unsigned int nLength);   // 0x0000000140773F70

static __forceinline unsigned long Scan_140772C10(unsigned int nMask)
{
    unsigned long n;
    if (!_BitScanForward(&n, nMask))
        return 32;
    return n;
}
static inline int StringLength_140772C10(const char* pText)
{
    const unsigned long long nOffset = (unsigned long long)pText & 15;
    const __m128i* pBlock = (const __m128i*)((unsigned long long)pText & ~15ull);

    __m128i vZero = _mm_setzero_si128();
    unsigned int nMask = ((unsigned int)_mm_movemask_epi8(_mm_cmpeq_epi8(vZero, *pBlock)) >> (int)nOffset) << (unsigned int)nOffset;
    unsigned long nIndex;
    if (!_BitScanForward(&nIndex, nMask))
    {
        do
        {
            ++pBlock;
            nMask = _mm_movemask_epi8(_mm_cmpeq_epi8(vZero, *pBlock));
        } while (!nMask);
        nIndex = Scan_140772C10(nMask);
    }
    return (int)((unsigned int)(unsigned long long)pBlock - (unsigned int)(unsigned long long)pText) + nIndex;
}
struct Temp_140772C10 : SharedRef_00000001405A5060
{
    __forceinline Temp_140772C10() {}
    __forceinline ~Temp_140772C10() { Shared_00000001405A5060* const p = pShared; if (p) p->Release(); }
};
struct View_140772C10
{
    const char* pText;              // 0x00
    unsigned int nLength;           // 0x08

    __forceinline View_140772C10() {}
    __forceinline View_140772C10(const char* p, unsigned int n) : pText(p), nLength(n) {}
    __forceinline View_140772C10(const char* p) : pText(p), nLength(StringLength_140772C10(p)) {}
    __forceinline View_140772C10(const Ref_140772C10& t) : pText(t.pShared ? t.pShared->Data() : nullptr), nLength(t.pShared ? t.pShared->nLength : 0) {}
};
__forceinline Ref_140772C10 Make_140772C10(const View_140772C10& t)
{
    if (!t.nLength)
        return Ref_140772C10();
    Temp_140772C10 tNew;
    return Ref_140772C10(static_cast<const Ref_140772C10&>(*sub_0000000140773860(reinterpret_cast<Ref_140772C10*>(&tNew), t.pText, t.nLength)));
}
struct Join_140772C10 : Ref_140772C10
{
    __forceinline Ref_140772C10 Add(const char* pText) const
    {
        Ref_140772C10 t(*this);
        sub_0000000140773F70(&t, pText, StringLength_140772C10(pText));
        return t;
    }
    __forceinline Ref_140772C10 Add(const Ref_140772C10& tB) const
    {
        Ref_140772C10 t(*this);
        const char* const p = tB.pShared ? tB.pShared->Data() : nullptr;
        if (p && *p)
            sub_0000000140773F70(&t, tB.pShared->Data(), tB.pShared->nLength);
        return t;
    }
};
extern const char g_0000000141668694[];   // 0x0000000141668694
// A name made of two parts with a colon between them; a long one lives in a shared text.
struct Name_140772C10
{
    char aText[0x100];              // 0x000
    Ref_140772C10 tLong;                    // 0x100
    View_140772C10 tText;                   // 0x108

    bool Set(const View_140772C10& tScope, const View_140772C10& tName);
};
// 0x0000000140772C10
bool Name_140772C10::Set(const View_140772C10& tScope, const View_140772C10& tName)
{
    const unsigned int nTotal = tName.nLength + (tScope.nLength ? tScope.nLength + 1 : 0);
    if (nTotal <= 255)
    {
        char* pTo = aText;
        if (tScope.nLength)
        {
            memcpy(pTo, tScope.pText, tScope.nLength);
            pTo += tScope.nLength;
            *pTo++ = ':';
        }
        memcpy(pTo, tName.pText, tName.nLength);
        pTo[tName.nLength] = 0;
        tText = View_140772C10(aText, nTotal);
        return true;
    }
    Ref_140772C10 tNew;
    if (tScope.nLength)
        tNew = static_cast<Join_140772C10&&>(static_cast<Join_140772C10&&>(Make_140772C10(tScope)).Add(g_0000000141668694)).Add(Make_140772C10(tName));
    else
        tNew = Make_140772C10(tName);
    sub_00000001405AD780(&tLong, tNew.pShared);
    tText = View_140772C10(tLong);
    return true;
}
