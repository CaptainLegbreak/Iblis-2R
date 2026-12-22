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

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct RefCount_141377B90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};
struct SharedPtr_141377B90
{
    void* pObject;
    RefCount_141377B90* pRep;

    ~SharedPtr_141377B90()
    {
        RefCount_141377B90* pCount = pRep;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pCount->DeleteThis();
        }
    }
};
struct First_141377B90
{
    char aData[0x20];

    ~First_141377B90();   // 0x0000000141378A90
};
struct Second_141377B90
{
    void* p;

    ~Second_141377B90();   // 0x0000000141351E60
};

struct Object_141377B90
{
    char unk0x00[0x10];
    First_141377B90 tHead;                // 0x10
    SharedPtr_141377B90 tFirst;           // 0x30
    SharedPtr_141377B90 tSecond;          // 0x40
    Second_141377B90 tTail;               // 0x50
};

// 0x0000000141377B90
Object_141377B90* sub_0000000141377B90(Object_141377B90* pObject, unsigned int nFlags)
{
    // non-original: a lambda around the body; its copies give the parameters the original's registers
    return [&, nFlags]() mutable -> Object_141377B90*
    {
        auto& nFlags2 = nFlags;
        pObject->~Object_141377B90();
        if (nFlags2 & 1)
            GetAllocator()->Free(pObject);
        return pObject;
    }();
}
