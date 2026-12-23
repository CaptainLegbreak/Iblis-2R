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

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Field_00000001408620E0;
void sub_0000000140145450(Field_00000001408620E0* pMap);   // 0x0000000140145450
struct Object_1406DC730;
void sub_00000001406DC730(Object_1406DC730* pThis);   // 0x00000001406DC730

struct RefCount_000000014054B420
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();              // 0x18
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};

struct Object_000000014054B420
{
    char aUnk000[0x160];
    RefCount_000000014054B420* pWeak;       // 0x160
    char aUnk168[0x170 - 0x168];
    char tMap[0x190 - 0x170];               // 0x170
    void* pData;                            // 0x190
    unsigned long long nSize;               // 0x198
    long long nCapacity;                    // 0x1A0: negative when the storage is not owned
};

// Scalar deleting destructor: frees the owned buffer, destroys the map, drops the weak reference, runs the base
// destructor and frees the object through the default allocator when bit 0 is set.
// 0x000000014054B420
Object_000000014054B420* sub_000000014054B420(Object_000000014054B420* pThis, unsigned int nFlags)
{
    if (pThis->nCapacity >= 0)
    {
        void* pData = pThis->pData;
        reinterpret_cast<IAllocator*>(sub_0000000140BB4BD0())->Free(pData);
    }
    sub_0000000140145450(reinterpret_cast<Field_00000001408620E0*>(pThis->tMap));
    RefCount_000000014054B420* pWeak = pThis->pWeak;
    if (pWeak && _InterlockedExchangeAdd(&pWeak->nWeaks, -1) == 1)
        pWeak->DeleteThis();
    sub_00000001406DC730(reinterpret_cast<Object_1406DC730*>(pThis));
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
