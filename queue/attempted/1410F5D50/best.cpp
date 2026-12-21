// iblis: std:c++17
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
void sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct _RTL_SRWLOCK { void* Ptr; };
struct _RTL_CONDITION_VARIABLE { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void WakeConditionVariable(_RTL_CONDITION_VARIABLE* pCondition);

unsigned long long* sub_000000014009A6D0(void* pDeque);   // 0x000000014009A6D0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417E0FB0[];   // 0x00000001417E0FB0
extern void* g_00000001417BDC50[];   // 0x00000001417BDC50

struct Locale_1410FAB30
{
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    float n10;                              // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int nLocale;                            // 0x20, a four-character code such as 'enUS'
};
void sub_0000000141224340(Locale_1410FAB30* pDest, const Locale_1410FAB30* pSrc);   // 0x0000000141224340

struct Payload_14113D830
{
    void* aData[5];

    Payload_14113D830() {}
    Payload_14113D830(const Payload_14113D830& other);   // 0x000000014006B8F0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct Bound_1410F7CC0
{
    void* p00;                              // 0x00
    bool b08;                               // 0x08
    Payload_14113D830 tObject;              // 0x10
    Locale_1410FAB30 tLocale;               // 0x38
    void* p60;                              // 0x60
};

struct Callable_1410F7CC0
{
    void** volatile pVtbl;                  // 0x00
    void* p08;                              // 0x08
    bool b10;                               // 0x10
    char aUnk11[0x07];
    Payload_14113D830 tObject;              // 0x18
    Locale_1410FAB30 tLocale;               // 0x40
    void* p68;                              // 0x68
};

inline void InitLocale(Locale_1410FAB30* pLocale)
{
    pLocale->pVtbl = g_00000001417E0FB0;
    pLocale->nLocale = 'enUS';
    pLocale->p08 = nullptr;
    pLocale->n14 = 0;
    pLocale->n18 = 0;
    pLocale->n1C = 0;
    pLocale->n10 = 0;
}

inline Callable_1410F7CC0* sub_00000001410F7CC0(Callable_1410F7CC0* pThis, const Bound_1410F7CC0* pBound)
{
    pThis->pVtbl = g_0000000141717548;
    pThis->p08 = pBound->p00;
    pThis->b10 = pBound->b08;
    new (&pThis->tObject) Payload_14113D830(pBound->tObject);
    Locale_1410FAB30* pLocale = &pThis->tLocale;
    InitLocale(pLocale);
    sub_0000000141224340(pLocale, &pBound->tLocale);
    pThis->p68 = pBound->p60;
    pThis->pVtbl = g_00000001417BDC50;
    return pThis;
}

struct D2Object1410F5EF0Strc;
void sub_00000001410F5EF0(D2Object1410F5EF0Strc* pObject);   // 0x00000001410F5EF0

void sub_00000001410F5F50();   // 0x00000001410F5F50

// A tagged word holding the callable inline or (low bit set) on the heap, with room for it inline.
struct Slot_1410F5D50
{
    Tagged14005F1C0 tWord;
    char aPad08[0x20];
};

struct Locals_1410F5D50
{
    Bound_1410F7CC0 tBound;
    Slot_1410F5D50 tSlot;
};

// The held object's destructor is its first virtual slot.
struct Held_1410F5D50
{
    virtual void Destroy(unsigned int nFlags);
};

// A queue of tagged callables guarded by a lock, with a condition variable to wake the worker.
struct WorkQueue_1410F5D50
{
    void* p00;                              // 0x00
    char aDeque[0x20];                      // 0x08
    _RTL_SRWLOCK tLock;                     // 0x28
    _RTL_CONDITION_VARIABLE tCondition;     // 0x30
};

struct Owner_1410F5D50
{
    void* p00;                              // 0x00
    WorkQueue_1410F5D50* pQueue;            // 0x08
};

// Binds this owner, the locale and the payload into a callable, then pushes it onto the work queue and wakes the
// worker.
// 0x00000001410F5D50
void sub_00000001410F5D50(Owner_1410F5D50* pThis, const Locale_1410FAB30* pLocale, const Payload_14113D830* pPayload)
{
    Locals_1410F5D50 tLocals;
    Bound_1410F7CC0& tBound = tLocals.tBound;
    Slot_1410F5D50& tSlot = tLocals.tSlot;
    tBound.b08 = true;
    tBound.p00 = (void*)&sub_00000001410F5F50;
    new (&tBound.tObject) Payload_14113D830(*pPayload);
    InitLocale(&tBound.tLocale);
    sub_0000000141224340(&tBound.tLocale, pLocale);
    tBound.p60 = pThis;

    Tagged14005F1C0* aSlot = &tSlot.tWord;
    aSlot[0].nValue = 1;
    void* pMemory = sub_0000000140BB4BD0()->Allocate(0x70, 0x10);
    if (pMemory != aSlot)
        aSlot[0].nValue = (unsigned long long)pMemory | 1;
    sub_00000001410F7CC0((Callable_1410F7CC0*)pMemory, &tBound);
    sub_00000001410F5EF0((D2Object1410F5EF0Strc*)&tBound.b08);

    WorkQueue_1410F5D50* pQueue = pThis->pQueue;
    AcquireSRWLockExclusive(&pQueue->tLock);
    unsigned long long* pEntry = sub_000000014009A6D0(pQueue->aDeque);
    *pEntry = 1;
    sub_000000014008F8C0(pEntry, &aSlot[0].nValue);
    ReleaseSRWLockExclusive(&pQueue->tLock);
    WakeConditionVariable(&pQueue->tCondition);

    Held_1410F5D50* pHeld = aSlot[0].bHeap ? (Held_1410F5D50*)(aSlot[0].nValue & ~1ull) : (Held_1410F5D50*)aSlot;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005F1C0(aSlot);
    }
}
