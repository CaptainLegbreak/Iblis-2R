// iblis: fp:fast
#include <iso646.h>
struct CRITICAL_SECTION_140EC5B90 { char aData[0x28]; };
extern "C" __declspec(dllimport) void EnterCriticalSection(CRITICAL_SECTION_140EC5B90*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(CRITICAL_SECTION_140EC5B90*);
extern "C" float sqrtf(float);
#pragma intrinsic(sqrtf)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
typedef void* (*Realloc_0000000140FBD9C0)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000140FBD9C0 g_0000000141CF8050;   // 0x0000000141CF8050
void* sub_0000000140771CE0(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771CE0

static inline void Free_140EC5B90(void* p, int nFlags)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, nFlags);
    else
        sub_0000000140771F10(p, nFlags);
}
static inline void* Realloc_(void* p, unsigned long long nSize, unsigned long long nAlign)
{
    if (nSize == 0)
    {
        if (p)
            Free_140EC5B90(p, 0);
        return nullptr;
    }
    if (g_0000000141CF8050)
        return g_0000000141CF8050(p, nSize, nAlign, 0);
    return sub_0000000140771CE0(p, nSize, nAlign, 0);
}

// A block that waits to be used again, and the frame it was given back in.
struct Block_140EC5B90
{
    void* pMemory;                          // 0x00
    int nFrame;                             // 0x08

    Block_140EC5B90(void* p, int n) : pMemory(p), nFrame(n) {}
};

struct Bucket_140EC5B90
{
    void* p00;                              // 0x00
    Block_140EC5B90* pData;                 // 0x08
    unsigned int nCount;                    // 0x10
    unsigned int nCapacity;                 // 0x14

    __forceinline bool SetCapacity(unsigned int n)
    {
        Block_140EC5B90* const p = (Block_140EC5B90*)Realloc_(pData, n * (unsigned long long)sizeof(Block_140EC5B90), 8);
        if (!p)
            return false;
        pData = p;
        nCapacity = n;
        return true;
    }
    static __forceinline unsigned int NextCapacity(unsigned int n) { return n == 0 ? 8 : n + n / 2 + 8; }
    __forceinline void Add(const Block_140EC5B90& t)
    {
        const unsigned int nIndex = nCount;
        if (nIndex >= nCapacity)
        {
            const unsigned int nNew = NextCapacity(nIndex + 1);
            if (nNew < nIndex + 1 or !SetCapacity(nNew))
                return;
        }
        nCount = nIndex + 1;
        if (Block_140EC5B90* const p = pData + nIndex)
            *p = t;
    }
};

struct Guard_140EC5B90
{
    CRITICAL_SECTION_140EC5B90* p;
    __forceinline Guard_140EC5B90(CRITICAL_SECTION_140EC5B90* pLock) : p(pLock) { EnterCriticalSection(p); }
    __forceinline ~Guard_140EC5B90() { LeaveCriticalSection(p); }
};

struct Pool_140EC5B90
{
    Bucket_140EC5B90* pBuckets;             // 0x00
    void* p08;
    CRITICAL_SECTION_140EC5B90 tLock;       // 0x10
    char pad38[4];
    int nFrame;                             // 0x3C
};

// Keeps a freed block for reuse in the bucket of its size, or frees it when it is too large for the buckets.
// 0x0000000140EC5B90
void sub_0000000140EC5B90(Pool_140EC5B90* pPool, void* pMemory, int nSize)
{
    const float fOver = (float)(nSize - 0x200) - 0.5f;
    const unsigned int nBucket = (int)(sqrtf((fOver > 0.0f ? fOver : 0.0f) * (1.0f / (0x100000 - 0x200))) * 64.0f);
    if (nBucket >= 0x40)
    {
        if (pMemory)
            Free_140EC5B90(pMemory, 1);
        return;
    }
    Bucket_140EC5B90& tBucket = pPool->pBuckets[nBucket];
    Guard_140EC5B90 tGuard(&pPool->tLock);
    const Block_140EC5B90 t = { pMemory, pPool->nFrame };
    tBucket.Add(t);
}
