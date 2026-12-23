
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// std::atomic as the compiler sees it: a plain access and a barrier the compiler may not move memory accesses across.
template<class T> struct Atomic
{
    T tValue;

    __forceinline operator T() const
    {
        _ReadWriteBarrier();
        const T t = tValue;
        _ReadWriteBarrier();
        return t;
    }
    __forceinline T operator=(T t)
    {
        _ReadWriteBarrier();
        tValue = t;
        _ReadWriteBarrier();
        return t;
    }
    __forceinline T volatile* operator&() { return &tValue; }
    __forceinline T const volatile* operator&() const { return &tValue; }
};
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)
#pragma intrinsic(_InterlockedExchangeAdd16)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct RefObject_00000001415BA440
{
    virtual void Destroy(int nFlags);
    Atomic<long> nRefs;
};

extern RefObject_00000001415BA440* g_0000000141E2AED8;   // 0x0000000141E2AED8
// iblis: differs the same global, seen through the types this unit names

struct SharedRef_14092F130
{
    RefObject_00000001415BA440* pShared;

    SharedRef_14092F130(RefObject_00000001415BA440* p) : pShared(p)
    {
        if (pShared)
            _InterlockedIncrement(&pShared->nRefs);
    }
    ~SharedRef_14092F130()
    {
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pShared, 0);
            else
                sub_00000001407E3030(pShared, 0);
        }
    }
};

struct IAllocator_14092F130
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct __declspec(align(16)) Global_1407C14D0
{
    bool bEnabled;                  // 0x000
    void* pData;                    // 0x008
    unsigned long long nCount;      // 0x010
    unsigned long long nCapacity;   // 0x018, top bit set while pData is the inline storage
    char aStorage[0x180];           // 0x020
    void* pUnknown1A0;              // 0x1A0
    const void* pTable;             // 0x1A8
    void* pUnknown1B0;              // 0x1B0
    void* pUnknown1B8;              // 0x1B8
    void* pUnknown1C0;              // 0x1C0
    void* pUnknown1C8;              // 0x1C8
    void* pUnknown1D0;              // 0x1D0
};
Global_1407C14D0* sub_00000001407C14D0();   // 0x00000001407C14D0

struct Job_14092F130
{
    virtual void Destroy(int nFlags);
    char aUnk08[0x28 - 0x08];
    Atomic<short> nRefs;               // 0x28
    Atomic<bool> bDone;                // 0x2A
};

void sub_000000014092ABE0(RefObject_00000001415BA440* pContext);   // 0x000000014092ABE0
// iblis: differs the same function, seen through the types this unit names

struct Owner_14092F130
{
    char aUnk00[0x64];
    bool bPending;                      // 0x64
    Job_14092F130* pJob;                // 0x68
};

// Waits for the pending job to finish (helping the shared context meanwhile), then drops the job.
// 0x000000014092F130
void sub_000000014092F130(Owner_14092F130* pThis)
{
    if (pThis->pJob)
    {
        SharedRef_14092F130 tContext(g_0000000141E2AED8);
        while (!pThis->pJob->bDone)
            sub_000000014092ABE0(tContext.pShared);
    }
    Job_14092F130* pJob = pThis->pJob;
    if (pJob && _InterlockedExchangeAdd16(&pJob->nRefs, -1) == 1)
    {
        pJob->Destroy(0);
        reinterpret_cast<IAllocator_14092F130*>(&sub_00000001407C14D0()->pTable)->Free(pJob);
    }
    pThis->pJob = nullptr;
    pThis->bPending = false;
}
