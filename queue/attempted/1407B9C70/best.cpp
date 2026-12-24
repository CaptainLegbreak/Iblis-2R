#include <xmmintrin.h>

extern const __m128 g_0000000141579B70;   // 0x0000000141579B70
extern const __m128 g_0000000141579B80;   // 0x0000000141579B80

// A 0x60-byte component: three pairs of vectors, reset to the defaults below.
struct Component_1407B9C70
{
    __m128 a[6];
};

struct Delegate_1407B9C70
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};

struct Pool_140173C70
{
    char _unk0x00[0x8];
    unsigned int** ppPages;                 // 0x08
    unsigned int** ppPagesEnd;              // 0x10
    char _unk0x18[0x38 - 0x18];
    Component_1407B9C70* pValues;           // 0x38
    char _unk0x40[0x80 - 0x40];
    Delegate_1407B9C70* pUpdateBegin;       // 0x80
    Delegate_1407B9C70* pUpdateEnd;         // 0x88
};
struct Registry_140173C70
{
    Pool_140173C70& sub_000000014051F3D0();   // 0x000000014051F3D0
};
Component_1407B9C70* sub_00000001404E8380(Pool_140173C70* pPool, Registry_140173C70* pRegistry, unsigned int nEntity);   // 0x00000001404E8380

static __forceinline bool Contains_1407B9C70(Pool_140173C70* pPool, unsigned int nEntity)
{
    unsigned long long nPage = (nEntity >> 8) & 0xFFF;
    unsigned int** ppPages = pPool->ppPages;
    return nPage < (unsigned long long)(pPool->ppPagesEnd - ppPages) && ppPages[nPage]
        && (ppPages[nPage][nEntity & 0xFF] & 0xFFFFF) != 0xFFFFF;
}

static __forceinline Component_1407B9C70& Get_1407B9C70(Pool_140173C70* pPool, unsigned int nEntity)
{
    return pPool->pValues[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}

// emplace_or_replace with the default value: resets the entity's component and tells the update delegates when it
// has one, otherwise adds it.
// 0x00000001407B9C70
Component_1407B9C70* sub_00000001407B9C70(Registry_140173C70* pRegistry, unsigned int nEntity)
{
    Pool_140173C70* pPool = &pRegistry->sub_000000014051F3D0();
    if (!Contains_1407B9C70(pPool, nEntity))
        return sub_00000001404E8380(pPool, pRegistry, nEntity);
    Component_1407B9C70& tValue = Get_1407B9C70(pPool, nEntity);
    tValue = Component_1407B9C70{ { g_0000000141579B70, g_0000000141579B80, g_0000000141579B70, g_0000000141579B80, g_0000000141579B70, g_0000000141579B80 } };
    Delegate_1407B9C70* pEnd = pPool->pUpdateEnd;
    for (Delegate_1407B9C70* pDelegate = pPool->pUpdateBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &Get_1407B9C70(pPool, nEntity);
}
