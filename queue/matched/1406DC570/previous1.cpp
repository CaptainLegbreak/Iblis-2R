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

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_1406DC570
{
    const void* pVtbl;               // 0x00
    void* pUnknown08;                // 0x08
    void* pData;                     // 0x10
    unsigned long long nCount;       // 0x18
    long long nCapacity;             // 0x20, negative: storage not owned
};
extern const char g_0000000141748298[];   // 0x0000000141748298

// Scalar deleting destructor: sets the vtable, frees the owned buffer, then frees the object when bit 0 is set.
// 0x00000001406DC570
Object_1406DC570* sub_00000001406DC570(Object_1406DC570* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_0000000141748298;
    if (pObject->nCapacity >= 0)
    {
        void* pMemory = pObject->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pObject->pData = 0;
    }
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
