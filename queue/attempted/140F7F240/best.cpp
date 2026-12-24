#include <xmmintrin.h>

void sub_00000001407949C0(void* pSource, void* pDest, int nCount);   // 0x00000001407949C0

struct Vec3_140F7F240
{
    float x, y, z;
    __forceinline void Set(__m128 v)
    {
        _mm_storel_pi((__m64*)this, v);
        _mm_store_ss(&z, _mm_movehl_ps(v, v));
    }
};

struct Object_140F7F240;
struct Pool_140F7F240
{
    char unk0x000[0x1D8];
    Object_140F7F240*** pPages;             // 0x1D8

    __forceinline Object_140F7F240** Find(int nHandle)
    {
        Object_140F7F240** pSlot = &pPages[(unsigned int)nHandle >> 9][nHandle & 0x1FF];
        return *pSlot ? pSlot : nullptr;
    }
};

struct Inner_140F7F240
{
    char unk0x00[0x08];
    Pool_140F7F240* pPool;                  // 0x08
    char unk0x10[0x08];
    int* pHandles;                          // 0x18
    char unk0x20[0x08];
    int nHandle;                            // 0x28
};

struct Source_140F7F240
{
    char unk0x00[0x08];
    Inner_140F7F240* pInner;                // 0x08
};

struct Desc_140F7F240
{
    char* pItems;                           // 0x00
    int nCount;                             // 0x08
    unsigned int nStride;                   // 0x0C
};

static __forceinline __m128 Read(Object_140F7F240* pObject, int nOffset, int nIndex, float fScale)
{
    const char* pValues = *(char* const*)((const char*)pObject + nOffset + 0x48);
    return _mm_mul_ps(_mm_set1_ps(fScale), _mm_loadu_ps((const float*)(pValues + (unsigned int)(nIndex << 4))));
}

// Writes a scaled vector from the source's objects into every item: one object for all, or one per item.
// 0x0000000140F7F240
void sub_0000000140F7F240(Desc_140F7F240* pDesc, Source_140F7F240* pSource, int nOffset, int nIndex, float fScale)
{
    Inner_140F7F240* pInner = pSource->pInner;
    Pool_140F7F240* pPool = pInner->pPool;
    int nHandle = pInner->nHandle;
    if (nHandle >= 0)
    {
        Object_140F7F240* pObject = *pPool->Find(nHandle);
        Vec3_140F7F240 tValue;
        tValue.Set(Read(pObject, nOffset, nIndex, fScale));
        sub_00000001407949C0(pDesc->pItems, &tValue, pDesc->nCount);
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
            Object_140F7F240* pObject = *(n >= 0 ? pPool->Find(n) : nullptr);
            vValue = Read(pObject, nOffset, nIndex, fScale);
        }
        ((Vec3_140F7F240*)p)->Set(vValue);
    }
}
