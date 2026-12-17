// Under the queue's spin lock, appends an entry with the given id and callback (moved in) and marks whether it
// runs once.
extern "C" void* _InterlockedExchangePointer(void* volatile* pTarget, void* pValue);
#pragma intrinsic(_InterlockedExchangePointer)
extern "C" void _mm_pause(void);
#pragma intrinsic(_mm_pause)
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

// A callback held in place: the stored object's own table destroys it (slot 0) and moves it (slot 2).
struct CallbackImpl_1406DB760
{
    virtual void Destroy(bool bFree);
    virtual void Slot1();
    virtual void MoveTo(void* pDest);
};
struct Callback_1406DB760
{
    struct Raw { alignas(8) unsigned char a[0x40]; } tRaw;    // 0x00
    bool bEngaged;                              // 0x40

    Callback_1406DB760() : tRaw() { bEngaged = false; }

    CallbackImpl_1406DB760* Get() { return reinterpret_cast<CallbackImpl_1406DB760*>(tRaw.a); }
    __forceinline void Reset()
    {
        if (bEngaged)
        {
            Get()->Destroy(false);
            bEngaged = false;
        }
    }
    __forceinline Callback_1406DB760& operator=(Callback_1406DB760&& tOther)
    {
        if (&tOther != this)
        {
            Reset();
            if (tOther.bEngaged)
            {
                tOther.Get()->MoveTo(tRaw.a);
                tOther.Reset();
                bEngaged = true;
            }
        }
        return *this;
    }
};
struct Element_1406DBDF0
{
    bool bOnce;                                 // 0x00
    unsigned char aPad[3];                      // 0x01
    int nId;                                    // 0x04
    Callback_1406DB760 tCallback;               // 0x08

    Element_1406DBDF0() : aPad(), nId(0xFFFFF), tCallback() { bOnce = false; }
};
struct Grow_00000001406DBDF0
{
    Element_1406DBDF0* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bExternal : 1;

    Element_1406DBDF0& Add()
    {
        if (nSize == nCapacity)
            Grow(nCapacity + 1);
        Element_1406DBDF0* pSlot = &pData[nSize];
        __assume(pSlot != nullptr);
        Element_1406DBDF0* pElement = new (pSlot) Element_1406DBDF0;
        ++nSize;
        return *pElement;
    }
    void Grow(unsigned long long nCount);
};
void sub_00000001406DBDF0(Grow_00000001406DBDF0* pThis, unsigned long long nCount);   // 0x00000001406DBDF0
inline void Grow_00000001406DBDF0::Grow(unsigned long long nCount) { sub_00000001406DBDF0(this, nCount); }

struct Queue_1406DB760
{
    char pad00[0x80];
    void* volatile pLock;                       // 0x80
    Grow_00000001406DBDF0 tEntries;             // 0x88
};

// 0x00000001406DB760
void sub_00000001406DB760(Queue_1406DB760* pThis, int nId, Callback_1406DB760* pCallback, int nMode)
{
    while (_InterlockedExchangePointer(&pThis->pLock, (void*)&pThis->pLock))
    {
        do
            _mm_pause();
        while (pThis->pLock);
    }
    Element_1406DBDF0& tEntry = pThis->tEntries.Add();
    tEntry.nId = nId;
    tEntry.tCallback = static_cast<Callback_1406DB760&&>(*pCallback);
    tEntry.bOnce = nMode == 1;
    pThis->pLock = nullptr;
}
