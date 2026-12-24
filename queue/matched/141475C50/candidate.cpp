// Scalar deleting destructor: drops its two callbacks and its shared object.
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_0000000141732DE8[];   // 0x0000000141732DE8
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Callable_141475C50
{
    virtual void Destroy(int bFree);
};
// A callable kept inline, or on the heap when bit 0 of its first word is set.
struct Callback_141475C50
{
    unsigned long long aWords[5];

    ~Callback_141475C50()
    {
        Callable_141475C50* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_141475C50*)(aWords[0] & ~1ull) : (Callable_141475C50*)this;
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};
struct RefCount_141475C50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C

    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};
struct Worker_141475D60;

struct Worker_141475D60
{
    bool Stop();   // 0x0000000141475D60
    const void* pVtbl;                      // 0x00
    char unk0x08[0x20];
    RefCount_141475C50* pRep;             // 0x28
    char unk0x30[0x30];
    Callback_141475C50 tFirst;            // 0x60
    Callback_141475C50 tSecond;           // 0x88
};

// 0x0000000141475C50
Worker_141475D60* sub_0000000141475C50(Worker_141475D60* pObject, unsigned int nFlags)
{
    // non-original: a lambda around the body; its copies give the parameters the original's registers
    return [&, nFlags]() mutable -> Worker_141475D60*
    {
        auto& nFlags2 = nFlags;
        pObject->pVtbl = g_0000000141732DE8;
        pObject->Stop();
        pObject->tSecond.~Callback_141475C50();
        pObject->tFirst.~Callback_141475C50();
        if (pObject->pRep)
            pObject->pRep->Release();
        if (nFlags2 & 1)
            GetAllocator()->Free(pObject);
        return pObject;
    }();
}
