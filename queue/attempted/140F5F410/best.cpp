#include <intrin.h>
struct Index_140F5F410
{
    unsigned int nValue;
};
extern Index_140F5F410 g_0000000141D38140;   // 0x0000000141D38140
extern int g_0000000141EBB210;   // 0x0000000141EBB210
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
void sub_0000000140F6B620(void* pThis);   // 0x0000000140F6B620

struct Ids_140F5F410
{
    const unsigned int* pData;              // 0x00
    unsigned int nCount;                    // 0x08

    __forceinline Ids_140F5F410 From(unsigned int n) const { return Ids_140F5F410{ pData + n, nCount - n }; }
};
// Numbers nStride bytes apart; empty when the step is too short for them.
struct StridedIds_140F5F410
{
    const unsigned int* pData;              // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline StridedIds_140F5F410() : pData(nullptr), nCount(0), nStride(0) {}
    __forceinline StridedIds_140F5F410(const void* p, unsigned int n, unsigned int s) : pData((const unsigned int*)p), nCount(n), nStride(s) {}
    __forceinline Ids_140F5F410 ToIds() const
    {
        Ids_140F5F410 t = { pData, nCount };
        if (!(!((nCount == 1) | (nStride == 4)))) return t; 
            t.pData = nullptr;
            t.nCount = 0;
         return t;
    }
};
struct Stream_140F5F410
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    unsigned int n10;                       // 0x10
    int nName;                              // 0x14

    __forceinline StridedIds_140F5F410 GetIds() const
    {
        if (!pData || (nStride - 1 <= 2) || !nCount)
            return StridedIds_140F5F410();
        return StridedIds_140F5F410(pData, nCount, nStride);
    }
};
struct Page_140F5F410
{
    char aPad00[0x10];
    unsigned int nCount;                    // 0x10
    char aPad14[0x14];
    Stream_140F5F410* pStreams;             // 0x28
    unsigned int nStreams;                  // 0x30

    inline Index_140F5F410 FindStream(int nName) const
    {
        if (nName)
        {
            for (unsigned int i = 0; i < nStreams; ++i)
            {
                if (nName == pStreams[i].nName)
                {
                    Index_140F5F410 nFound;
                    nFound.nValue = i;
                    return nFound;
                }
            }
        }
        return g_0000000141D38140;
    }
    __forceinline StridedIds_140F5F410 GetIds(const int& nName) const
    {
        const Index_140F5F410 nStream = FindStream(nName);
        if (nStream.nValue != g_0000000141D38140.nValue)
        {
            
            return pStreams[nStream.nValue].GetIds();
        }
        return StridedIds_140F5F410();
    }
};
struct Particles_140F5F410
{
    char aPad00[0x48];
    char aLock[0x28];                       // 0x48
    char aPad70[4];
    volatile long nTotal;                   // 0x74
};
struct Store_140F5F410;
struct Medium_140F5F410
{
    char aPad00[0x10];
    Store_140F5F410* pStore;                // 0x10
};
struct Renderer_140F5F410
{
    char aPad00[0x10];
    Medium_140F5F410* pMedium;              // 0x10
};
void sub_0000000140EFC500(Store_140F5F410* pStore, const Ids_140F5F410* pIds);   // 0x0000000140EFC500

__forceinline void Release(Renderer_140F5F410* pRenderer, const Ids_140F5F410& tAll, unsigned int nCount)
{
    const Ids_140F5F410 tIds = { tAll.pData + nCount, tAll.nCount - nCount };
    sub_0000000140EFC500(pRenderer->pMedium->pStore, &tIds);
}
__forceinline void Give(Renderer_140F5F410* pRenderer, const Ids_140F5F410& tIds) { sub_0000000140EFC500(pRenderer->pMedium->pStore, &tIds); }

// Shortens a page to its first nCount particles: gives the ids of the others back, then sets the new count on the page,
// on its streams and in the total.
// 0x0000000140F5F410
void sub_0000000140F5F410(Renderer_140F5F410* pRenderer, Particles_140F5F410* pParticles, Page_140F5F410* pPage, unsigned int nCount)
{
    Release(pRenderer, pPage->GetIds(g_0000000141EBB210).ToIds(), nCount);
    const unsigned int nOld = pPage->nCount;
    sub_0000000140F6B620(pParticles);
    pPage->nCount = nCount;
    for (unsigned int i = 0; i < pPage->nStreams; ++i)
        pPage->pStreams[i].nCount = nCount;
    _InterlockedExchangeAdd(&pParticles->nTotal, (long)(nCount - nOld));
    LeaveCriticalSection((CRITICAL_SECTION*)pParticles->aLock);
}
