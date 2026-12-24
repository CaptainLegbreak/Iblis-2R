extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

// An intrusively counted object (count at +0xC, destroyed through slot 3).
struct Counted_140583010
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Destroy();
    int n08;                                // 0x08
    volatile long nRefs;                    // 0x0C
};

struct Object_140583010
{
    char pad000[0x160];
    Counted_140583010* pShared;             // 0x160
    char pad168[8];
    void* pBuffer;                          // 0x170
    char pad178[8];
    long long nCapacity;                    // 0x180 (negative: buffer not owned)
};

struct Object_14066CB00;
void sub_000000014066CB00(Object_14066CB00* pThis);   // 0x000000014066CB00

// Scalar deleting destructor: frees the owned buffer, drops the shared reference, runs the base destructor, then
// frees the object when asked.
// 0x0000000140583010
Object_140583010* sub_0000000140583010(Object_140583010* pThis, unsigned int nFlags)
{
    if (pThis->nCapacity >= 0)
    {
        void* pBuffer = pThis->pBuffer;
        sub_0000000140B3AC60()->Free(pBuffer);
        pThis->pBuffer = 0;
    }
    Counted_140583010* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        pShared->Destroy();
    sub_000000014066CB00((Object_14066CB00*)pThis);
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
