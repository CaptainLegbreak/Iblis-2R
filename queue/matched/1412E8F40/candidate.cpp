// Scalar deleting destructor: lets go of the two shared objects between its members.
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

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct RefCount_1412E8F40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};
struct SharedPtr_1412E8F40
{
    void* pObject;
    RefCount_1412E8F40* pRep;

    ~SharedPtr_1412E8F40()
    {
        RefCount_1412E8F40* pCount = pRep;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pCount->DeleteThis();
        }
    }
};
struct First_1412E8F40
{
    char aData[0x20];

    ~First_1412E8F40();   // 0x00000001412E9E40
};
struct Second_1412E8F40
{
    void* p;

    ~Second_1412E8F40();   // 0x00000001412CCB20
};

struct Object_1412E8F40
{
    char unk0x00[0x10];
    First_1412E8F40 tHead;                // 0x10
    SharedPtr_1412E8F40 tFirst;           // 0x30
    SharedPtr_1412E8F40 tSecond;          // 0x40
    Second_1412E8F40 tTail;               // 0x50
};

// 0x00000001412E8F40
Object_1412E8F40* sub_00000001412E8F40(Object_1412E8F40* pObject, unsigned int nFlags)
{
    // non-original: a lambda around the body; its copies give the parameters the original's registers
    return [&, nFlags]() mutable -> Object_1412E8F40*
    {
        auto& nFlags2 = nFlags;
        pObject->~Object_1412E8F40();
        if (nFlags2 & 1)
            GetAllocator()->Free(pObject);
        return pObject;
    }();
}
