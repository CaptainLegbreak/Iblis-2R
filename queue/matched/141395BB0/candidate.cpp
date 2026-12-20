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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct RefCount_141395BB0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Payload_141395BB0
{
    void* pUnknown;
};

extern void* g_000000014171D658[];   // 0x000000014171D658

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Block_141395BB0
{
    const void* pVtbl;                      // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
    Payload_141395BB0 tPayload;             // 0x10

    Block_141395BB0()
    {
        nUses = 1;
        nWeaks = 1;
        pVtbl = g_000000014171D658;
    }
};

struct Owner_141395BB0
{
    char aPad[0x38];
    Payload_141395BB0* pPayload;            // 0x38
    RefCount_141395BB0* pRep;               // 0x40
};

// Returns the shared payload, creating it (with its reference-count block) on first use.
// 0x0000000141395BB0
Payload_141395BB0* sub_0000000141395BB0(Owner_141395BB0* pThis)
{
    if (!pThis->pPayload)
    {
        void* pMemory = GetAllocator()->Allocate(0x18, 0x10);
        Block_141395BB0* pBlock = pMemory ? new (pMemory) Block_141395BB0() : nullptr;
        RefCount_141395BB0* pOld = pThis->pRep;
        pThis->pPayload = &pBlock->tPayload;
        pThis->pRep = reinterpret_cast<RefCount_141395BB0*>(pBlock);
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
