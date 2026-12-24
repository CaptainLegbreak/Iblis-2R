extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedDecrement(long volatile* pTarget);
#pragma intrinsic(_InterlockedDecrement)

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

struct RefCount_141306D50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Payload_141306D50
{
    void* pUnknown;
};

extern void* g_0000000141631598[];   // 0x0000000141631598

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Block_141306D50
{
    const void* pVtbl;                      // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
    Payload_141306D50 tPayload;             // 0x10

    Block_141306D50()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_0000000141631598;
    }
};

struct Owner_141306D50
{
    char aPad[0x38];
    Payload_141306D50* pPayload;            // 0x38
    RefCount_141306D50* pRep;               // 0x40
};

// Returns the shared payload, creating it (with its reference-count block) on first use.
// 0x0000000141306D50
Payload_141306D50* sub_0000000141306D50(Owner_141306D50* pThis)
{
    if (!pThis->pPayload)
    {
        void* pMemory = GetAllocator()->Allocate(0x18, 0x10);
        Block_141306D50* pBlock = pMemory ? new (pMemory) Block_141306D50() : nullptr;
        RefCount_141306D50* pOld = pThis->pRep;
        pThis->pPayload = &pBlock->tPayload;
        pThis->pRep = reinterpret_cast<RefCount_141306D50*>(pBlock);
        if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
        {
            pOld->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pOld->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pOld->DeleteThis();
        }
    }
    return pThis->pPayload;
}
