// Scalar deleting destructor: destroys the map at 0x28, frees the owned buffer at 0x10, falls back to the base vtable, then frees the object through the default allocator when bit 0 of the flags is set.

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Map_1404D6EC0;
void sub_00000001404D6EC0(Map_1404D6EC0* pMap);   // 0x00000001404D6EC0

extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern void* g_00000001416872C0[];   // 0x00000001416872C0

struct Object_1412E4910
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x10 - 0x08];
    void* pData;                            // 0x10
    unsigned long long nSize;               // 0x18
    long long nCapacity;                    // 0x20  negative: storage not owned
    char aMap[0x20];                        // 0x28  Map_1404D6EC0
};

// 0x00000001412E4910
Object_1412E4910* sub_00000001412E4910(Object_1412E4910* pObject, unsigned int nFlags)
{
    sub_00000001404D6EC0(reinterpret_cast<Map_1404D6EC0*>(pObject->aMap));
    if (pObject->nCapacity >= 0)
    {
        void* pMemory = pObject->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pObject->pData = nullptr;
    }
    pObject->pVtbl = (const char*)g_00000001416872C0;
    if (nFlags & 1)
    {
        IAllocator* pAllocator = g_pAllocator;
        if (!pAllocator)
        {
            g_DefaultAllocator.pVtbl = g_000000014169B820;
            pAllocator = (IAllocator*)&g_DefaultAllocator;
            g_pAllocator = pAllocator;
        }
        pAllocator->Free(pObject);
    }
    return pObject;
}
