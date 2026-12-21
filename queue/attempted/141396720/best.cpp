// Constructs a listener holding three objects locked from weak references, then installs a one-pointer callable
// capturing it into the first object's callback slot by swapping it in, destroying the callable that was there.

extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

extern void* g_00000001418027E8[];   // 0x00000001418027E8
extern void* g_0000000141802858[];   // 0x0000000141802858

struct PayloadInfo_14008F8C0;
struct IPayload_14008F8C0
{
    virtual void Destroy(int nFlags);
    virtual void Unknown08();
    virtual void GetInfo(PayloadInfo_14008F8C0* pInfo);
    virtual void MoveTo(void* pWhere);
};

union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// Bit 0 set: the slot holds a heap pointer (1 alone is empty); clear: the object lives in the slot itself.
struct Slot_14008F8C0
{
    unsigned long long nValue;

    IPayload_14008F8C0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14008F8C0*)(nValue & ~1ull) : (IPayload_14008F8C0*)this;
    }
};

struct PayloadSlot_14111A250 { unsigned long long nValue; char aStorage[32]; };
void sub_000000014111A250(PayloadSlot_14111A250* pThis, PayloadSlot_14111A250* pOther);   // 0x000000014111A250

inline void ClearSlot_141396720(PayloadSlot_14111A250* pSlot)
{
    IPayload_14008F8C0* pObject = ((Slot_14008F8C0*)pSlot)->Get();
    if (pObject)
    {
        pObject->Destroy(0);
        sub_000000014005F1C0((Tagged14005F1C0*)pSlot);
    }
}

struct Callable_141396720
{
    void** pVtbl;
    void* pCapture;
};

struct RefCount_141396720
{
    void** pVtbl;                           // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

struct Source_141396720
{
    char aUnk0x00[0x28];
    PayloadSlot_14111A250 tCallback;        // 0x28
};

template <class T>
struct WeakRef_141396720
{
    T* pObject;
    RefCount_141396720* pRep;
};

template <class T>
struct StrongRef_141396720
{
    T* pObject;
    RefCount_141396720* pRep;

    StrongRef_141396720(const WeakRef_141396720<T>& other)
    {
        pObject = other.pObject;
        RefCount_141396720* pOtherRep = other.pRep;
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

struct Listener_141396720
{
    void** pVtbl;                                   // 0x00
    StrongRef_141396720<Source_141396720> tSource;  // 0x08
    StrongRef_141396720<void> tSecond;              // 0x18
    StrongRef_141396720<void> tThird;               // 0x28

    Listener_141396720(const WeakRef_141396720<Source_141396720>& source, const WeakRef_141396720<void>& second, const WeakRef_141396720<void>& third);
};

// 0x0000000141396720
Listener_141396720::Listener_141396720(const WeakRef_141396720<Source_141396720>& source, const WeakRef_141396720<void>& second, const WeakRef_141396720<void>& third)
    : pVtbl(g_00000001418027E8), tSource(source), tSecond(second), tThird(third)
{
    PayloadSlot_14111A250 tSlot;
    Callable_141396720* pCallable = (Callable_141396720*)&tSlot;
    pCallable->pVtbl = g_0000000141802858;
    pCallable->pCapture = this;
    sub_000000014111A250(&tSlot, &tSource.pObject->tCallback);
    ClearSlot_141396720(&tSlot);
}
