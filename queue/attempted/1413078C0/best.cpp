// Constructs a listener holding three objects locked from weak references, then installs a one-pointer callable
// capturing it into the first object's callback slot by swapping it in, destroying the callable that was there.

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

extern void* g_0000000141715868[];   // 0x0000000141715868
extern void* g_00000001417159B0[];   // 0x00000001417159B0

struct PayloadInfo_14007FF80;
struct IPayload_14007FF80
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_14007FF80* pInfo);
    virtual void MoveTo(void* pWhere);
};

union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_14007FF80
{
    unsigned long long nValue;

    IPayload_14007FF80* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14007FF80*)(nValue & ~1ull) : (IPayload_14007FF80*)this;
    }
};

struct PayloadSlot_141095C00 { unsigned long long nValue; char aStorage[32]; };
void sub_0000000141095C00(PayloadSlot_141095C00* pThis, PayloadSlot_141095C00* pOther);   // 0x0000000141095C00

inline void ClearSlot_1413078C0(PayloadSlot_141095C00* pSlot)
{
    IPayload_14007FF80* pObject = ((Slot_14007FF80*)pSlot)->Get();
    if (pObject)
    {
        pObject->Destroy(0);
        sub_000000014005EF70((Tagged14005F1C0*)pSlot);
    }
}

struct Callable_1413078C0
{
    void** pVtbl;
    void* pCapture;
};

struct RefCount_1413078C0
{
    void** pVtbl;                           // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

struct Source_1413078C0
{
    char aUnk0x00[0x28];
    PayloadSlot_141095C00 tCallback;        // 0x28
};

template <class T>
struct WeakRef_1413078C0
{
    T* pObject;
    RefCount_1413078C0* pRep;
};

template <class T>
struct StrongRef_1413078C0
{
    T* pObject;
    RefCount_1413078C0* pRep;

    StrongRef_1413078C0(const WeakRef_1413078C0<T>& other)
    {
        pObject = other.pObject;
        RefCount_1413078C0* pOtherRep = other.pRep;
        pRep = pOtherRep;
        if (pOtherRep)
        {
            long nCount = pOtherRep->nUses;
            for (;;)
            {
                if (nCount == 0)
                {
                    pObject = nullptr;
                    break;
                }
                long nOld = _InterlockedCompareExchange(&pOtherRep->nUses, nCount + 1, nCount);
                if (nOld == nCount)
                    break;
                nCount = nOld;
            }
        }
    }
};

struct Listener_1413078C0
{
    void** pVtbl;                                   // 0x00
    StrongRef_1413078C0<Source_1413078C0> tSource;  // 0x08
    StrongRef_1413078C0<void> tSecond;              // 0x18
    StrongRef_1413078C0<void> tThird;               // 0x28

    Listener_1413078C0(const WeakRef_1413078C0<Source_1413078C0>& source, const WeakRef_1413078C0<void>& second, const WeakRef_1413078C0<void>& third);
};

// 0x00000001413078C0
Listener_1413078C0::Listener_1413078C0(const WeakRef_1413078C0<Source_1413078C0>& source, const WeakRef_1413078C0<void>& second, const WeakRef_1413078C0<void>& third)
    : pVtbl(g_0000000141715868), tSource(source), tSecond(second), tThird(third)
{
    PayloadSlot_141095C00 tSlot;
    Callable_1413078C0* pCallable = (Callable_1413078C0*)&tSlot;
    pCallable->pVtbl = g_00000001417159B0;
    pCallable->pCapture = this;
    sub_0000000141095C00(&tSlot, &tSource.pObject->tCallback);
    ClearSlot_1413078C0(&tSlot);
}
