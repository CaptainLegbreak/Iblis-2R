#include <xmmintrin.h>

void sub_0000000140805AE0(void* pSource, void* pDest, int nCount);   // 0x0000000140805AE0

struct Vec3_141003510
{
    float x, y, z;
    __forceinline void Set(__m128 v)
    {
        _mm_storel_pi((__m64*)this, v);
        _mm_store_ss(&z, _mm_movehl_ps(v, v));
    }
};

struct Object_141003510;
struct Pool_141003510
{
    char unk0x000[0x1D8];
    Object_141003510*** pPages;             // 0x1D8

    __forceinline Object_141003510** Find(int nHandle)
    {
        Object_141003510** pSlot = &pPages[(unsigned int)nHandle >> 9][nHandle & 0x1FF];
        return *pSlot ? pSlot : nullptr;
    }
};

struct Inner_141003510
{
    char unk0x00[0x08];
    Pool_141003510* pPool;                  // 0x08
    char unk0x10[0x08];
    int* pHandles;                          // 0x18
    char unk0x20[0x08];
    int nHandle;                            // 0x28
};

struct Source_141003510
{
    char unk0x00[0x08];
    Inner_141003510* pInner;                // 0x08
};

struct Desc_141003510
{
    char* pItems;                           // 0x00
    int nCount;                             // 0x08
    unsigned int nStride;                   // 0x0C
};

static __forceinline __m128 Read(Object_141003510* pObject, int nOffset, int nIndex, float fScale)
{
    const char* pValues = *(char* const*)((const char*)pObject + nOffset + 0x48);
    return _mm_mul_ps(_mm_set1_ps(fScale), _mm_loadu_ps((const float*)(pValues + (unsigned int)(nIndex << 4))));
}

// Writes a scaled vector from the source's objects into every item: one object for all, or one per item.
// 0x0000000141003510
void sub_0000000141003510(Desc_141003510* pDesc, Source_141003510* pSource, int nOffset, int nIndex, float fScale)
{
    Inner_141003510* pInner = pSource->pInner;
    Pool_141003510* pPool = pInner->pPool;
    int nHandle = pInner->nHandle;
    if (nHandle >= 0)
    {
        Object_141003510* pObject = *pPool->Find(nHandle);
        Vec3_141003510 tValue;
        tValue.Set(Read(pObject, nOffset, nIndex, fScale));
        sub_0000000140805AE0(pDesc->pItems, &tValue, pDesc->nCount);
        return;
    }
    char* p = pDesc->pItems;
    const int* pHandle = pInner->pHandles;
    unsigned int nSize = pDesc->nStride ? pDesc->nStride * pDesc->nCount : 12;
    int nLast = -1;
    __m128 vValue = _mm_setzero_ps();
    for (char* pEnd = p + nSize; p < pEnd; p += pDesc->nStride, ++pHandle)
    {
        int n = *pHandle;
        if (n != nLast)
        {
            nLast = n;
            Object_141003510* pObject = *(n >= 0 ? pPool->Find(n) : nullptr);
            vValue = Read(pObject, nOffset, nIndex, fScale);
        }
        ((Vec3_141003510*)p)->Set(vValue);
    }
}
