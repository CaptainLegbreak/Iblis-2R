extern "C" void _mm_mfence(void);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;
};

struct Delegate_140F319A0
{
    void* pObject;                          // 0x00
    void (*pfnCall)(void*);                 // 0x08
};
struct sub_0000000140E90910_Guard
{
    long volatile* pLock;
};

struct Source_140FE0DB0 : Shared_00000001405A5060
{
    char unk0x10[0x4C - 0x10];
    unsigned bFlag0 : 1;                    // 0x4C
    unsigned bFlag1 : 1;
    unsigned bFlag2 : 1;
    unsigned bFlag3 : 1;
    unsigned bFlag4 : 1;
    unsigned bFlag5 : 1;
    char unk0x50[0x1C8 - 0x50];
    char aListeners[0x10];                  // 0x1C8
    long volatile nListenerLock;            // 0x1D8
};

struct ViewFlags_140FE0DB0
{
    unsigned bA : 1;
    unsigned bB : 1;
    unsigned bC : 1;
    unsigned bD : 1;
    unsigned bE : 1;
    unsigned bF : 1;
    unsigned nPad : 10;
    unsigned bA2 : 1;
    unsigned bB2 : 1;
    unsigned bC2 : 1;
    unsigned bD2 : 1;
    unsigned bE2 : 1;
    unsigned bF2 : 1;
};

struct View_140FE0DB0
{
    char unk0x00[0x14];
    unsigned nFlags;                        // 0x14
    char unk0x18[0x70 - 0x18];
    SharedRef_00000001405A5060 tSource;     // 0x70
    char unk0x78[8];
    void* p80;                              // 0x80
};

void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0
void sub_00000001408D2A70(void* pListeners, Delegate_140F319A0* pDelegate);   // 0x00000001408D2A70
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780
void sub_00000001408CD130(sub_0000000140E90910_Guard* pGuard, void* pMutex);   // 0x00000001408CD130
void sub_0000000140E8AF90(void* pArray, int* pIndex, Delegate_140F319A0* pDelegate);   // 0x0000000140E8AF90
void sub_0000000140FE08E0(void* pThis);   // 0x0000000140FE08E0

struct Slot_140FE0DB0
{
    int nIndex;
    int nPad;
};

inline unsigned MakeFlags(bool a, bool b, bool c, bool d, bool e, bool f)
{
    return (((((f << 1 | e) << 1 | d) << 1 | c) << 1 | b) << 1) | a;
}

// Points the view at a new source: unhooks its change callback from the old source, takes the new one, copies the
// new source's flags into its own and hooks the callback into the new source under its listener lock, then refreshes.
// 0x0000000140FE0DB0
void sub_0000000140FE0DB0(View_140FE0DB0* pThis, Shared_00000001405A5060** ppSource, Slot_140FE0DB0 tSlot)
{
    Source_140FE0DB0* pSource = (Source_140FE0DB0*)pThis->tSource.pShared;
    pThis->p80 = nullptr;
    if (pSource != *ppSource)
    {
        if (pSource)
        {
            Delegate_140F319A0 tDelegate;
            tDelegate.pfnCall = sub_0000000140FE08E0;
            tDelegate.pObject = sub_00000001402DCFB0(pThis);
            sub_00000001408D2A70(pSource->aListeners, &tDelegate);
        }
        sub_00000001405AD780(&pThis->tSource, *ppSource);
        pSource = (Source_140FE0DB0*)pThis->tSource.pShared;
        if (pSource)
        {
            bool b1 = pSource->bFlag1, b2 = pSource->bFlag2, b3 = pSource->bFlag3, b4 = pSource->bFlag4, b5 = pSource->bFlag5;
            pThis->nFlags = MakeFlags(b1, b2, b3, b5, b4, true) | MakeFlags(b1, false, false, false, b4, true) << 16;
            Delegate_140F319A0 tDelegate;
            tDelegate.pfnCall = sub_0000000140FE08E0;
            tDelegate.pObject = sub_00000001402DCFB0(pThis);
            sub_0000000140E90910_Guard tGuard;
            sub_00000001408CD130(&tGuard, (void*)&pSource->nListenerLock);
            sub_0000000140E8AF90(pSource->aListeners, &tSlot.nIndex, &tDelegate);
            _mm_mfence();
            _InterlockedExchange(tGuard.pLock, 0);
        }
    }
    sub_0000000140FE08E0(pThis);
}
