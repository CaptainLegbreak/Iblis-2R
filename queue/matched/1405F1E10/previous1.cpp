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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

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
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

// An intrusively counted object (count at +0xC, destroyed through slot 3).
struct Counted_1405F1E10
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Destroy();
    int n08;                                // 0x08
    volatile long nRefs;                    // 0x0C
};

struct Object_1405F1E10
{
    char pad000[0x160];
    Counted_1405F1E10* pShared;             // 0x160
    char pad168[8];
    void* pBuffer;                          // 0x170
    char pad178[8];
    long long nCapacity;                    // 0x180 (negative: buffer not owned)
};

struct Object_1406DC730;
void sub_00000001406DC730(Object_1406DC730* pThis);   // 0x00000001406DC730

// Scalar deleting destructor: frees the owned buffer, drops the shared reference, runs the base destructor, then
// frees the object when asked.
// 0x00000001405F1E10
Object_1405F1E10* sub_00000001405F1E10(Object_1405F1E10* pThis, unsigned int nFlags)
{
    if (pThis->nCapacity >= 0)
    {
        void* pBuffer = pThis->pBuffer;
        sub_0000000140BB4BD0()->Free(pBuffer);
        pThis->pBuffer = 0;
    }
    Counted_1405F1E10* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        pShared->Destroy();
    sub_00000001406DC730((Object_1406DC730*)pThis);
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
