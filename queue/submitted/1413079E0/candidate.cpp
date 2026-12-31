extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

extern void* g_0000000141715808[];   // 0x0000000141715808
extern void* g_00000001417158A8[];   // 0x00000001417158A8
extern void* g_00000001417158D8[];   // 0x00000001417158D8

struct RefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    bool IncrementIfNonZero()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

struct IPayload_14007FF80
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
void sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
struct PayloadSlot_141095C00;
void sub_0000000141095C00(PayloadSlot_141095C00* pThis, PayloadSlot_141095C00* pOther);   // 0x0000000141095C00

// Something to call: bit 0 set means that it lies on the heap (1 alone is nothing), clear that it is kept here.
struct Slot_1413079E0
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    IPayload_14007FF80* Get() { return (*(unsigned char*)&nValue & 1) ? (IPayload_14007FF80*)(nValue & ~1ull) : (IPayload_14007FF80*)this; }
    void Clear()
    {
        IPayload_14007FF80* const p = Get();
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
    void MoveFrom(Slot_1413079E0& t)
    {
        sub_000000014007FF80(&nValue, &t.nValue);
        t.Clear();
    }
    void Swap(Slot_1413079E0& t)
    {
        Slot_1413079E0 tKept;               // no destructor: the last move leaves nothing in it
        tKept.nValue = 1;
        tKept.MoveFrom(*this);
        MoveFrom(t);
        t.MoveFrom(tKept);
    }
};
struct Function_1413079E0 : Slot_1413079E0
{
    Function_1413079E0(void** pVtable, void* pOwner)
    {
        void** const p = (void**)this;
        p[0] = pVtable;
        p[1] = pOwner;
    }
    ~Function_1413079E0() { Clear(); }
};
struct Variable_1413079E0
{
    Slot_1413079E0 tChanged;            // 0x00
    char a28[0x28];
    Slot_1413079E0 tRead;               // 0x50
};
struct Shared_1413079E0
{
    Variable_1413079E0* pObject;            // 0x00
    RefCount* pRefCount;                    // 0x08

    Shared_1413079E0(const Shared_1413079E0& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            pObject = nullptr;
    }
    ~Shared_1413079E0();
};
struct Weak_1413079E0
{
    void* pObject;                          // 0x00
    RefCount* pRefCount;                    // 0x08

    Weak_1413079E0(const Weak_1413079E0& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        if (pRefCount)
            _InterlockedExchangeAdd(&pRefCount->nWeaks, 1);
    }
    ~Weak_1413079E0()
    {
        RefCount* const p = pRefCount;
        if (p && _InterlockedExchangeAdd(&p->nWeaks, -1) == 1)
            p->DeleteThis();
    }
};
struct Watcher_1413079E0
{
    void** pVtable;                         // 0x00
    Shared_1413079E0 tVariable;             // 0x08
    Weak_1413079E0 tOwner;                  // 0x18

    Watcher_1413079E0(const Shared_1413079E0& tTheVariable, Weak_1413079E0 tTheOwner);
};

// Watches a console variable for its owner: takes the place of what the variable called when it was read and when it changed.
// 0x00000001413079E0
Watcher_1413079E0::Watcher_1413079E0(const Shared_1413079E0& tTheVariable, Weak_1413079E0 tTheOwner)
    : pVtable(g_00000001417158D8), tVariable(tTheVariable), tOwner(tTheOwner)
{
    {
        Function_1413079E0 t(g_00000001417158A8, this);
        t.Swap(tVariable.pObject->tRead);
    }
    {
        Function_1413079E0 t(g_0000000141715808, this);
        sub_0000000141095C00((PayloadSlot_141095C00*)&t, (PayloadSlot_141095C00*)&tVariable.pObject->tChanged);
    }
}
