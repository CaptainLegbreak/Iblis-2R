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

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Field_00000001407F0EA0;
void sub_000000014011F900(Field_00000001407F0EA0* pMap);   // 0x000000014011F900
struct Object_14066CB00;
void sub_000000014066CB00(Object_14066CB00* pThis);   // 0x000000014066CB00

struct RefCount_00000001404DCBC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();              // 0x18
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};

struct Object_00000001404DCBC0
{
    char aUnk000[0x160];
    RefCount_00000001404DCBC0* pWeak;       // 0x160
    char aUnk168[0x170 - 0x168];
    char tMap[0x190 - 0x170];               // 0x170
    void* pData;                            // 0x190
    unsigned long long nSize;               // 0x198
    long long nCapacity;                    // 0x1A0: negative when the storage is not owned
};

// Scalar deleting destructor: frees the owned buffer, destroys the map, drops the weak reference, runs the base
// destructor and frees the object through the default allocator when bit 0 is set.
// 0x00000001404DCBC0
Object_00000001404DCBC0* sub_00000001404DCBC0(Object_00000001404DCBC0* pThis, unsigned int nFlags)
{
    if (pThis->nCapacity >= 0)
    {
        void* pData = pThis->pData;
        reinterpret_cast<IAllocator*>(sub_0000000140B3AC60())->Free(pData);
    }
    sub_000000014011F900(reinterpret_cast<Field_00000001407F0EA0*>(pThis->tMap));
    RefCount_00000001404DCBC0* pWeak = pThis->pWeak;
    if (pWeak && _InterlockedExchangeAdd(&pWeak->nWeaks, -1) == 1)
        pWeak->DeleteThis();
    sub_000000014066CB00(reinterpret_cast<Object_14066CB00*>(pThis));
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
