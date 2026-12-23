// iblis: eh:sc
// Scalar deleting destructor: closes what the object holds at 0x88, runs the base destructor, then frees it when asked to.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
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
        _ReadWriteBarrier();   // non-original: keeps the two stores in this order
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_00000001417769E0[];   // 0x00000001417769E0
void sub_0000000140B1FCD0(void* pHandle) noexcept;   // 0x0000000140B1FCD0
struct Object_140B23EB0;
void sub_0000000140B23EB0(Object_140B23EB0* pObject) noexcept;   // 0x0000000140B23EB0

struct Object_140B23EB0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x80];
    void* pHandle;                          // 0x88
};

// 0x0000000140B22950
Object_140B23EB0* sub_0000000140B22950(Object_140B23EB0* pObject, unsigned int nFlags) noexcept
{
    pObject->pVtbl = g_00000001417769E0;
    sub_0000000140B1FCD0(pObject->pHandle);
    sub_0000000140B23EB0(pObject);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
