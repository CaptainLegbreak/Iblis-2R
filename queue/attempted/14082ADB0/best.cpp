#include <xmmintrin.h>

extern const __m128 g_000000014165B910;   // 0x000000014165B910
extern const __m128 g_000000014165B920;   // 0x000000014165B920

// A 0x60-byte component: three pairs of vectors, reset to the defaults below.
struct Component_14082ADB0
{
    __m128 a[6];
};

struct Delegate_14082ADB0
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

struct Pool_1401B15C0
{
    char _unk0x00[0x8];
    unsigned int** ppPages;                 // 0x08
    unsigned int** ppPagesEnd;              // 0x10
    char _unk0x18[0x38 - 0x18];
    Component_14082ADB0* pValues;           // 0x38
    char _unk0x40[0x80 - 0x40];
    Delegate_14082ADB0* pUpdateBegin;       // 0x80
    Delegate_14082ADB0* pUpdateEnd;         // 0x88
};
struct Registry_1401B15C0
{
    Pool_1401B15C0& sub_000000014058DDA0();   // 0x000000014058DDA0
};
Component_14082ADB0* sub_0000000140556C20(Pool_1401B15C0* pPool, Registry_1401B15C0* pRegistry, unsigned int nEntity);   // 0x0000000140556C20

static __forceinline bool Contains_14082ADB0(Pool_1401B15C0* pPool, unsigned int nEntity)
{
    unsigned long long nPage = (nEntity >> 8) & 0xFFF;
    unsigned int** ppPages = pPool->ppPages;
    return nPage < (unsigned long long)(pPool->ppPagesEnd - ppPages) && ppPages[nPage]
        && (ppPages[nPage][nEntity & 0xFF] & 0xFFFFF) != 0xFFFFF;
}

static __forceinline Component_14082ADB0& Get_14082ADB0(Pool_1401B15C0* pPool, unsigned int nEntity)
{
    return pPool->pValues[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}

// emplace_or_replace with the default value: resets the entity's component and tells the update delegates when it
// has one, otherwise adds it.
// 0x000000014082ADB0
Component_14082ADB0* sub_000000014082ADB0(Registry_1401B15C0* pRegistry, unsigned int nEntity)
{
    Pool_1401B15C0* pPool = &pRegistry->sub_000000014058DDA0();
    if (!Contains_14082ADB0(pPool, nEntity))
        return sub_0000000140556C20(pPool, pRegistry, nEntity);
    Component_14082ADB0& tValue = Get_14082ADB0(pPool, nEntity);
    tValue = Component_14082ADB0{ { g_000000014165B910, g_000000014165B920, g_000000014165B910, g_000000014165B920, g_000000014165B910, g_000000014165B920 } };
    Delegate_14082ADB0* pEnd = pPool->pUpdateEnd;
    for (Delegate_14082ADB0* pDelegate = pPool->pUpdateBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &Get_14082ADB0(pPool, nEntity);
}
