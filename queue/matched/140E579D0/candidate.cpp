// Starts a batch on a state: waits for the state to be ready, resets it, takes the list of items over, sums their counts, keeps the
// smallest positive limit and the flags, and takes a pool entry when there is anything to do.
#include <atomic>
#include <intrin.h>
#include <xmmintrin.h>

#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedExchange)
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);

struct Entry_140E5A100
{
    struct Vtbl
    {
        void (*Slot0)(Entry_140E5A100* pThis);
        void (*Destroy)(Entry_140E5A100* pThis);
    };
    Vtbl* pVtbl;                            // 0x00
    long nRefs;                             // 0x08
};
// A counted reference to a pool entry.
struct Ref_140E5A100
{
    Entry_140E5A100* pEntry;

    void Release()
    {
        Entry_140E5A100* p = pEntry;
        if (p)
        {
            pEntry = nullptr;
            // non-original: the atomic decrement through std::atomic gives the frame the original has
            if (((*(std::atomic<int>*)(&p->nRefs))--) == 1)
                p->pVtbl->Destroy(p);
        }
    }
    Ref_140E5A100& operator=(Ref_140E5A100&& rOther)
    {
        Entry_140E5A100* p = pEntry;
        pEntry = rOther.pEntry;
        rOther.pEntry = p;
        rOther.Release();
        return *this;
    }
    ~Ref_140E5A100()
    {
        Entry_140E5A100* p = pEntry;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            p->pVtbl->Destroy(p);
    }
};
struct Pools_140E59EF0
{
    Ref_140E5A100 sub_0000000140E59EF0();   // 0x0000000140E59EF0
};
struct Renderer_140E579D0
{
    char unk0x00000[0x1B520];
    Pools_140E59EF0 tPools;                 // 0x1B520
};
extern Renderer_140E579D0* g_0000000141D1F6C8;   // 0x0000000141D1F6C8
extern float g_0000000141F78F58;   // 0x0000000141F78F58

struct Item_140E579D0
{
    int n00;                                // 0x00
    unsigned int nCount;                    // 0x04
    char unk0x08[0x28];
    float fLimit;                           // 0x30
    unsigned char nFlags;                   // 0x34
    unsigned char n35;                      // 0x35
    unsigned char bDirty;                   // 0x36
};
struct Items_140E579D0
{
    char* pData;                            // 0x00
    unsigned int nItems;                    // 0x08
    unsigned int nStride;                   // 0x0C

    Item_140E579D0* Get(unsigned int nIndex) const { return *reinterpret_cast<Item_140E579D0**>(pData + nIndex * nStride); }
};
struct State_140E57950
{
    char unk0x00[0x59];
    bool bFlag59;                           // 0x59
    unsigned char n5A;                      // 0x5A
    unsigned char bDirty;                   // 0x5B
    unsigned int nTotal;                    // 0x5C
    float fLimit;                           // 0x60
    char unk0x64[0xC];
    Items_140E579D0 tItems;                 // 0x70
    char unk0x80[0x40];
    Ref_140E5A100 pHeld;                    // 0xC0
    void* hReady;                           // 0xC8
    long volatile nReady;                   // 0xD0
};
struct State_140E58920;
void sub_0000000140E57950(State_140E57950* pThis);   // 0x0000000140E57950
void sub_0000000140E58920(State_140E58920* pState, bool bContinue);   // 0x0000000140E58920
bool sub_0000000140776F10(float fValue);   // 0x0000000140776F10

inline float Min(float a, float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b))); }

// 0x0000000140E579D0
bool sub_0000000140E579D0(State_140E57950* pState, const Items_140E579D0* pItems)
{
    if (!pState->nReady)
    {
        if (WaitForSingleObjectEx(pState->hReady, 0, 0) == 0)
        {
            _InterlockedExchange(&pState->nReady, 1);
            sub_0000000140E57950(pState);
        }
        else
            sub_0000000140E58920(reinterpret_cast<State_140E58920*>(pState), true);
    }
    sub_0000000140E57950(pState);
    pState->tItems = *pItems;
    float fLimit = g_0000000141F78F58;
    for (unsigned int i = 0; i < pState->tItems.nItems; ++i)
    {
        const Item_140E579D0* pItem = pState->tItems.Get(i);
        pState->nTotal += pItem->nCount;
        const float fItem = pItem->fLimit;
        if (fItem > 0.0f)
            fLimit = Min(fLimit, fItem);
        pState->bFlag59 = pState->bFlag59 || (pItem->nFlags & 1);
        pState->bDirty = pItem->bDirty;
    }
    if (sub_0000000140776F10(fLimit))
        pState->fLimit = fLimit;
    if (pState->nTotal > 0)
    {
        pState->pHeld = g_0000000141D1F6C8->tPools.sub_0000000140E59EF0();
        if (!pState->pHeld.pEntry)
            return false;
    }
    return pState->nTotal > 0;
}
