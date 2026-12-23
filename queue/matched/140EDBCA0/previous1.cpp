// Starts a batch on a state: waits for the state to be ready, resets it, takes the list of items over, sums their counts, keeps the
// smallest positive limit and the flags, and takes a pool entry when there is anything to do.
#include <atomic>
#include <intrin.h>
#include <xmmintrin.h>

#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedExchange)
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);

struct Entry_140EDE3D0
{
    struct Vtbl
    {
        void (*Slot0)(Entry_140EDE3D0* pThis);
        void (*Destroy)(Entry_140EDE3D0* pThis);
    };
    Vtbl* pVtbl;                            // 0x00
    long nRefs;                             // 0x08
};
// A counted reference to a pool entry.
struct Ref_140EDE3D0
{
    Entry_140EDE3D0* pEntry;

    void Release()
    {
        Entry_140EDE3D0* p = pEntry;
        if (p)
        {
            pEntry = nullptr;
            // non-original: the atomic decrement through std::atomic gives the frame the original has
            if (((*(std::atomic<int>*)(&p->nRefs))--) == 1)
                p->pVtbl->Destroy(p);
        }
    }
    Ref_140EDE3D0& operator=(Ref_140EDE3D0&& rOther)
    {
        Entry_140EDE3D0* p = pEntry;
        pEntry = rOther.pEntry;
        rOther.pEntry = p;
        rOther.Release();
        return *this;
    }
    ~Ref_140EDE3D0()
    {
        Entry_140EDE3D0* p = pEntry;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            p->pVtbl->Destroy(p);
    }
};
struct Pools_140EDE1C0
{
    Ref_140EDE3D0 sub_0000000140EDE1C0();   // 0x0000000140EDE1C0
};
struct Renderer_140EDBCA0
{
    char unk0x00000[0x1B520];
    Pools_140EDE1C0 tPools;                 // 0x1B520
};
extern Renderer_140EDBCA0* g_0000000141E0E8F0;   // 0x0000000141E0E8F0
extern const float g_0000000142068548;   // 0x0000000142068548

struct Item_140EDBCA0
{
    int n00;                                // 0x00
    unsigned int nCount;                    // 0x04
    char unk0x08[0x28];
    float fLimit;                           // 0x30
    unsigned char nFlags;                   // 0x34
    unsigned char n35;                      // 0x35
    unsigned char bDirty;                   // 0x36
};
struct Items_140EDBCA0
{
    char* pData;                            // 0x00
    unsigned int nItems;                    // 0x08
    unsigned int nStride;                   // 0x0C

    Item_140EDBCA0* Get(unsigned int nIndex) const { return *reinterpret_cast<Item_140EDBCA0**>(pData + nIndex * nStride); }
};
struct State_140EDBC20
{
    char unk0x00[0x59];
    bool bFlag59;                           // 0x59
    unsigned char n5A;                      // 0x5A
    unsigned char bDirty;                   // 0x5B
    unsigned int nTotal;                    // 0x5C
    float fLimit;                           // 0x60
    char unk0x64[0xC];
    Items_140EDBCA0 tItems;                 // 0x70
    char unk0x80[0x40];
    Ref_140EDE3D0 pHeld;                    // 0xC0
    void* hReady;                           // 0xC8
    long volatile nReady;                   // 0xD0
};
struct State_140EDCBF0;
void sub_0000000140EDBC20(State_140EDBC20* pThis);   // 0x0000000140EDBC20
void sub_0000000140EDCBF0(State_140EDCBF0* pState, bool bContinue);   // 0x0000000140EDCBF0
bool sub_00000001407E8030(float fValue);   // 0x00000001407E8030

inline float Min(float a, float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b))); }

// 0x0000000140EDBCA0
bool sub_0000000140EDBCA0(State_140EDBC20* pState, const Items_140EDBCA0* pItems)
{
    if (!pState->nReady)
    {
        if (WaitForSingleObjectEx(pState->hReady, 0, 0) == 0)
        {
            _InterlockedExchange(&pState->nReady, 1);
            sub_0000000140EDBC20(pState);
        }
        else
            sub_0000000140EDCBF0(reinterpret_cast<State_140EDCBF0*>(pState), true);
    }
    sub_0000000140EDBC20(pState);
    pState->tItems = *pItems;
    float fLimit = g_0000000142068548;
    for (unsigned int i = 0; i < pState->tItems.nItems; ++i)
    {
        const Item_140EDBCA0* pItem = pState->tItems.Get(i);
        pState->nTotal += pItem->nCount;
        const float fItem = pItem->fLimit;
        if (fItem > 0.0f)
            fLimit = Min(fLimit, fItem);
        pState->bFlag59 = pState->bFlag59 || (pItem->nFlags & 1);
        pState->bDirty = pItem->bDirty;
    }
    if (sub_00000001407E8030(fLimit))
        pState->fLimit = fLimit;
    if (pState->nTotal > 0)
    {
        pState->pHeld = g_0000000141E0E8F0->tPools.sub_0000000140EDE1C0();
        if (!pState->pHeld.pEntry)
            return false;
    }
    return pState->nTotal > 0;
}
