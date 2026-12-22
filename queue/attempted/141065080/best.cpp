extern "C" void _mm_mfence(void);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};

struct Delegate_140FB5CD0
{
    void* pObject;                          // 0x00
    void (*pfnCall)(void*);                 // 0x08
};
struct sub_0000000140F14C40_Guard
{
    long volatile* pLock;
};

struct Source_141065080 : Shared_0000000140614050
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

struct ViewFlags_141065080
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

struct View_141065080
{
    char unk0x00[0x14];
    unsigned nFlags;                        // 0x14
    char unk0x18[0x70 - 0x18];
    SharedRef_0000000140614050 tSource;     // 0x70
    char unk0x78[8];
    void* p80;                              // 0x80
};

void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0
void sub_00000001409443A0(void* pListeners, Delegate_140FB5CD0* pDelegate);   // 0x00000001409443A0
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0
void sub_000000014093E9A0(sub_0000000140F14C40_Guard* pGuard, void* pMutex);   // 0x000000014093E9A0
void sub_0000000140F0F2C0(void* pArray, int* pIndex, Delegate_140FB5CD0* pDelegate);   // 0x0000000140F0F2C0
void sub_0000000141064BB0(void* pThis);   // 0x0000000141064BB0

struct Slot_141065080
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
// 0x0000000141065080
void sub_0000000141065080(View_141065080* pThis, Shared_0000000140614050** ppSource, Slot_141065080 tSlot)
{
    Source_141065080* pSource = (Source_141065080*)pThis->tSource.pShared;
    pThis->p80 = nullptr;
    if (pSource != *ppSource)
    {
        if (pSource)
        {
            Delegate_140FB5CD0 tDelegate;
            tDelegate.pfnCall = sub_0000000141064BB0;
            tDelegate.pObject = sub_00000001403264A0(pThis);
            sub_00000001409443A0(pSource->aListeners, &tDelegate);
        }
        sub_000000014061D0E0(&pThis->tSource, *ppSource);
        pSource = (Source_141065080*)pThis->tSource.pShared;
        if (pSource)
        {
            bool b1 = pSource->bFlag1, b2 = pSource->bFlag2, b3 = pSource->bFlag3, b4 = pSource->bFlag4, b5 = pSource->bFlag5;
            pThis->nFlags = MakeFlags(b1, b2, b3, b5, b4, true) | MakeFlags(b1, false, false, false, b4, true) << 16;
            Delegate_140FB5CD0 tDelegate;
            tDelegate.pfnCall = sub_0000000141064BB0;
            tDelegate.pObject = sub_00000001403264A0(pThis);
            sub_0000000140F14C40_Guard tGuard;
            sub_000000014093E9A0(&tGuard, (void*)&pSource->nListenerLock);
            sub_0000000140F0F2C0(pSource->aListeners, &tSlot.nIndex, &tDelegate);
            _mm_mfence();
            _InterlockedExchange(tGuard.pLock, 0);
        }
    }
    sub_0000000141064BB0(pThis);
}
