extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
#include <new>
typedef void (*Free_00000001405A5060)(void*, int);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void** ppBlock);   // 0x0000000140771F10
typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called, since it stands in for the hook

static inline void FreeBlock(void* p)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, 0);
    else
        reinterpret_cast<Free_00000001405A5060>(sub_0000000140771F10)(p, 0);
}

static inline void* AllocBlock(unsigned long long nSize)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, 8, 0);
    return sub_0000000140771E50(nSize, 8, 0);
}

// 0x28 bytes of settings; +8/+0xC a range.
struct sub_0000000140FB47F0Params
{
    unsigned long long n00;
    float fMin;                             // 0x08
    float fMax;                             // 0x0C
    unsigned long long a10[3];
};
extern sub_0000000140FB47F0Params g_0000000141DCBDC8;  // 0x0000000141DCBDC8

struct Source_140E8AD00
{
    char aUnk00[0x70];
    sub_0000000140FB47F0Params* pRange;                // 0x70
};

struct Config_140E8AD00
{
    char aUnk00[0x1CC];
    bool bOverride;                         // 0x1CC
    char aUnk1CD[3];
    float fMin;                             // 0x1D0
    float fMax;                             // 0x1D4
};

struct Object_140E8AD00
{
    char aUnk00[0x10];
    Source_140E8AD00* pSource;              // 0x10
    char aUnk18[0x20];
    Config_140E8AD00* pConfig;              // 0x38
    sub_0000000140FB47F0Params* pRange;                // 0x40
};

// Keeps a private copy of the source's range (or the default) with the config's limits applied, or drops it when the
// config does not override.
// 0x0000000140E8AD00
void sub_0000000140E8AD00(Object_140E8AD00* pThis)
{
    if (!pThis->pConfig->bOverride)
    {
        if (pThis->pRange)
        {
            FreeBlock(pThis->pRange);
            pThis->pRange = nullptr;
        }
        return;
    }
    const sub_0000000140FB47F0Params* pFrom = pThis->pSource->pRange ? pThis->pSource->pRange : &g_0000000141DCBDC8;
    if (!pThis->pRange)
    {
        sub_0000000140FB47F0Params* pRange = (sub_0000000140FB47F0Params*)AllocBlock(sizeof(sub_0000000140FB47F0Params));
        if (pRange)
        {
            *pRange = *pFrom;
            pThis->pRange = pRange;
        }
        else
        {
            memset(&pThis->pRange, 0, sizeof(pThis->pRange));
        }
    }
    else
    {
        *pThis->pRange = *pFrom;
    }
    float f = pThis->pConfig->fMin;
    if (f >= 0.0f)
        pThis->pRange->fMin = f;
    f = pThis->pConfig->fMax;
    if (f >= 0.0f)
        pThis->pRange->fMax = f;
    sub_0000000140FB47F0Params* pRange = pThis->pRange;
    if (pRange->fMin > pRange->fMax)
    {
        float fMin = pRange->fMin;
        pRange->fMin = pRange->fMax;
        pRange->fMax = fMin;
    }
}
