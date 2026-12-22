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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_000000014181FA88[];   // 0x000000014181FA88
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Callable_141504290
{
    virtual void Destroy(int bFree);
};
// A callable kept inline, or on the heap when bit 0 of its first word is set.
struct Callback_141504290
{
    unsigned long long aWords[5];

    ~Callback_141504290()
    {
        Callable_141504290* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_141504290*)(aWords[0] & ~1ull) : (Callable_141504290*)this;
        if (pTarget)
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};
struct RefCount_141504290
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
struct Object_141504290;
void sub_00000001415043A0(Object_141504290* pObject);   // 0x00000001415043A0

struct Object_141504290
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x20];
    RefCount_141504290* pRep;             // 0x28
    char unk0x30[0x30];
    Callback_141504290 tFirst;            // 0x60
    Callback_141504290 tSecond;           // 0x88
};

// 0x0000000141504290
Object_141504290* sub_0000000141504290(Object_141504290* pObject, unsigned int nFlags)
{
    // non-original: a lambda around the body; its copies give the parameters the original's registers
    return [&, nFlags]() mutable -> Object_141504290*
    {
        auto& nFlags2 = nFlags;
        pObject->pVtbl = g_000000014181FA88;
        sub_00000001415043A0(pObject);
        pObject->tSecond.~Callback_141504290();
        pObject->tFirst.~Callback_141504290();
        if (pObject->pRep)
            pObject->pRep->Release();
        if (nFlags2 & 1)
            GetAllocator()->Free(pObject);
        return pObject;
    }();
}
