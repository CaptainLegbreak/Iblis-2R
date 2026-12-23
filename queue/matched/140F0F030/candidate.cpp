extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
#include <new>
typedef void (*Free_0000000140614050)(void*, int);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void** ppBlock);   // 0x00000001407E3030
typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called, since it stands in for the hook

static inline void FreeBlock(void* p)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(p, 0);
    else
        reinterpret_cast<Free_0000000140614050>(sub_00000001407E3030)(p, 0);
}

static inline void* AllocBlock(unsigned long long nSize)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, 8, 0);
    return sub_00000001407E2F70(nSize, 8, 0);
}

// 0x28 bytes of settings; +8/+0xC a range.
struct sub_0000000141038AC0Params
{
    unsigned long long n00;
    float fMin;                             // 0x08
    float fMax;                             // 0x0C
    unsigned long long a10[3];
};
extern sub_0000000141038AC0Params g_0000000141EBB198;  // 0x0000000141EBB198

struct Source_140F0F030
{
    char aUnk00[0x70];
    sub_0000000141038AC0Params* pRange;                // 0x70
};

struct Config_140F0F030
{
    char aUnk00[0x1CC];
    bool bOverride;                         // 0x1CC
    char aUnk1CD[3];
    float fMin;                             // 0x1D0
    float fMax;                             // 0x1D4
};

struct Object_140F0F030
{
    char aUnk00[0x10];
    Source_140F0F030* pSource;              // 0x10
    char aUnk18[0x20];
    Config_140F0F030* pConfig;              // 0x38
    sub_0000000141038AC0Params* pRange;                // 0x40
};

// Keeps a private copy of the source's range (or the default) with the config's limits applied, or drops it when the
// config does not override.
// 0x0000000140F0F030
void sub_0000000140F0F030(Object_140F0F030* pThis)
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
    const sub_0000000141038AC0Params* pFrom = pThis->pSource->pRange ? pThis->pSource->pRange : &g_0000000141EBB198;
    if (!pThis->pRange)
    {
        sub_0000000141038AC0Params* pRange = (sub_0000000141038AC0Params*)AllocBlock(sizeof(sub_0000000141038AC0Params));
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
    sub_0000000141038AC0Params* pRange = pThis->pRange;
    if (pRange->fMin > pRange->fMax)
    {
        float fMin = pRange->fMin;
        pRange->fMin = pRange->fMax;
        pRange->fMax = fMin;
    }
}
