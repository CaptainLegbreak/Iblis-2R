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

typedef void* (*Realloc_0000000140FBD9C0)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000140FBD9C0 g_0000000141CF8050;   // 0x0000000141CF8050
void* sub_0000000140771CE0(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771CE0

inline void* Alloc_140773860(unsigned long long nSize, unsigned long long nAlign)
{
    if (nSize == 0)
        return nullptr;
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}
inline void Free_140773860(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

extern const char g_00000001416686B0[];   // 0x00000001416686B0
// The characters of a shared text, after their count and length.
struct Shared_00000001405A5060
{
    const void* pVtbl;                      // 0x00
    long volatile nRefs;                    // 0x08
    int volatile n0C;                       // 0x0C
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    int n14;
    unsigned int nCapacity;                 // 0x18
    int n1C;
    union { char aText[16]; char* pText; }; // 0x20: the characters, or the address of them
};
struct Packed_140773860
{
    unsigned int nLength : 31;
    unsigned int bElsewhere : 1;
};
struct Ref_140773860
{
    Shared_00000001405A5060* pShared;       // 0x00
};
// non-original: stands in for inlined code with byte storage that the compiler drops again.
__forceinline void DroppedBuffer_140773860(int n) { char aBuffer[16]; aBuffer[n & 15] = 0; }

__forceinline void Copy_140773860(char* pTo, const char* pFrom, unsigned int n)
{
    if (n < 16)
    {
        char* p = pTo + n;
        const long long nAway = pFrom - pTo;
        do
        {
            --p;
            *p = (&p[0])[nAway];
        } while (--n);
        return;
    }
    memcpy(pTo, pFrom, n);
}
__forceinline void Init_140773860(Shared_00000001405A5060* p, unsigned int nLength)
{
    p->nRefs = 0;
    p->nLength = nLength;
    p->n0C = 0;
    p->pVtbl = g_00000001416686B0;
}
__forceinline Shared_00000001405A5060* Make_140773860(const char* pText, unsigned int nLength)
{
    if (nLength)
    {
        const unsigned long long nMask = ~15u;
        Shared_00000001405A5060* const p = static_cast<Shared_00000001405A5060*>(Alloc_140773860(((nLength + 16u) & nMask) + 32ull, 16));
        if (p)
        {
            Init_140773860(p, nLength);
            char* pTo = p->aText;
            if (static_cast<int>(nLength) < 0)
                pTo = p->pText;
            _mm_storeu_ps(reinterpret_cast<float*>(pTo + (static_cast<unsigned long long>(nLength) & nMask)), _mm_setzero_ps());
            if (pText)
                Copy_140773860(pTo, pText, nLength);
            return p;
        }
    }
    return nullptr;
}
// Makes a shared text of nLength characters, copied from pText unless there is none.
// 0x0000000140773860
Ref_140773860* sub_0000000140773860(Ref_140773860* pOut, const char* pText, unsigned int nLength)
{
    DroppedBuffer_140773860(3);
    Shared_00000001405A5060* const p = Make_140773860(pText, nLength);
    pOut->pShared = p;
    if (p)
        ++*(std::atomic<int>*)&p->nRefs;
    return pOut;
}
