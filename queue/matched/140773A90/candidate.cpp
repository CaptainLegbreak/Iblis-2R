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

inline void* Alloc_140773A90(unsigned long long nSize, unsigned long long nAlign)
{
    if (nSize == 0)
        return nullptr;
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}
inline void Free_140773A90(void* pMemory)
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
struct Packed_140773A90
{
    unsigned int nLength : 31;
    unsigned int bElsewhere : 1;
};
struct Ref_140773A90
{
    Shared_00000001405A5060* pShared;       // 0x00
};

__forceinline void* Realloc_140773A90(void* pMemory, unsigned long long nSize, unsigned long long nAlign)
{
    if (nSize == 0)
    {
        if (pMemory)
            Free_140773A90(pMemory);
        return nullptr;
    }
    if (g_0000000141CF8050)
        return g_0000000141CF8050(pMemory, nSize, nAlign, 0);
    return sub_0000000140771CE0(pMemory, nSize, nAlign, 0);
}
// non-original: the last two parameters stand in for arguments that link-time code generation dropped; nothing reads them.
// Makes room for nSize characters and their end in a text whose characters are elsewhere, with 256 to spare.
// 0x0000000140773A90
bool sub_0000000140773A90(Shared_00000001405A5060* pThis, unsigned int nSize, void* pUnused1, void* pUnused2)
{
    const unsigned int nNeed = nSize + 1;
    if (nNeed > pThis->nCapacity)
    {
        const unsigned int nNew = (nNeed + 255 + 15) & ~15u;
        char* const pNew = static_cast<char*>(Realloc_140773A90(pThis->pText, nNew, 16));
        if (!pNew)
            return false;
        memset(pNew + pThis->nCapacity, 0, nNew - pThis->nCapacity);
        pThis->nCapacity = static_cast<unsigned int>(nNew);
        pThis->pText = pNew;
    }
    return true;
}
