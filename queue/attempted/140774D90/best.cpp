#include <intrin.h>
#include <new>
#include <atomic>

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x140772820, 0x140797890)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Place {};
inline void* operator new(unsigned long long, void* pWhere, Place) noexcept { return pWhere; }

inline void* Alloc_140774D90(unsigned long long nSize, unsigned long long nAlign)
{
    if (nSize == 0)
        return nullptr;
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}
inline void Free_140774D90(void* pMemory)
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
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[16];                         // 0x20: the characters, or the address of them

    __forceinline char* Data()
    {
        char* sz = aText;
        if (nLength >= 0)
            return sz;
        return *(char**)sz;
    }
    __forceinline void AddRef() { ++*(std::atomic<int>*)&nRefs; }
    __forceinline void Release()
    {
        if ((*(std::atomic<int>*)&nRefs)-- == 1)
        {
            Destroy(0);
            Free_140774D90(this);
        }
    }
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
__declspec(noalias) void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780
struct NoInit_140774D90 {};
struct Ref_140774D90 : SharedRef_00000001405A5060
{
    __forceinline Ref_140774D90() { pShared = nullptr; }
    __forceinline Ref_140774D90(Shared_00000001405A5060* p) { pShared = p; if (p) p->AddRef(); }
    __forceinline Ref_140774D90(const Ref_140774D90& t) { pShared = t.pShared; if (pShared) pShared->AddRef(); }
    __forceinline Ref_140774D90(NoInit_140774D90) {}
    // Assigns by value: the parameter carries the old text away.
    __forceinline void Take(Ref_140774D90 t)
    {
        Shared_00000001405A5060* const pOld = pShared;
        pShared = t.pShared;
        t.pShared = pOld;
        sub_00000001405AD780(&t, nullptr);
        t.Leave();
        t.pShared = nullptr;
    }
    __forceinline void Leave()
    {
        if (pShared && (*(std::atomic<int>*)&pShared->nRefs)-- == 1)
        {
            Shared_00000001405A5060* const p = pShared;
            p->Destroy(0);
            Free_140774D90(p);
        }
    }
    __forceinline void Drop() { Shared_00000001405A5060* const p = pShared; if (p) p->Release(); pShared = nullptr; }
    __forceinline ~Ref_140774D90() { Shared_00000001405A5060* const p = pShared; if (p) p->Release(); }
};

Ref_140774D90* sub_0000000140773860(Ref_140774D90* pOut, const char* pText, int nLength);   // 0x0000000140773860
struct Text_140774D90
{
    Ref_140774D90 tRef;

    __forceinline char* Data() const { return tRef.pShared ? tRef.pShared->Data() : nullptr; }
    __forceinline unsigned int Size() const { return tRef.pShared ? tRef.pShared->nLength & 0x3FFFFFFF : 0; }
    Ref_140774D90* Replaced(Ref_140774D90* pOut, char cFrom, char cTo) const;
};

// Answers a copy of the text with every cFrom replaced by cTo, 16 characters at a time.
// 0x0000000140774D90
Ref_140774D90* Text_140774D90::Replaced(Ref_140774D90* pOut, char cFrom, char cTo) const
{
    pOut->pShared = nullptr;
    Shared_00000001405A5060* const pText = tRef.pShared;
    if (!pText)
        return pOut;
    const char* pFrom = pText->Data();
    if (!pFrom)
        return pOut;
    const unsigned int nLength = pText->nLength & 0x3FFFFFFF;
    {
        NoInit_140774D90 tNo;
        Ref_140774D90 tNew(tNo);
        pOut->Take(*sub_0000000140773860(&tNew, nullptr, nLength));
    }
    char* pTo = pOut->pShared ? pOut->pShared->Data() : nullptr;
    if (pTo)
    {
        const __m128i vFrom = _mm_set1_epi8(cFrom);
        const __m128i vTo = _mm_set1_epi8(cTo);
        char* const pEnd = pTo + nLength;
        while (pTo < pEnd)
        {
            const __m128i vSame = _mm_cmpeq_epi8(_mm_loadu_si128(reinterpret_cast<const __m128i*>(pFrom)), vFrom);
            _mm_storeu_si128(reinterpret_cast<__m128i*>(pTo), _mm_or_si128(_mm_andnot_si128(vSame, _mm_loadu_si128(reinterpret_cast<const __m128i*>(pFrom))), _mm_and_si128(vSame, vTo)));
            pTo += 16;
            pFrom += 16;
        }
    }
    return pOut;
}
