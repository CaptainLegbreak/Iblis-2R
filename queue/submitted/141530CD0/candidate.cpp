// iblis: eh:sc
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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        _ReadWriteBarrier();
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
extern const char g_0000000141821D68[];   // 0x0000000141821D68
struct Object_141530CD0
{
    const void* pVtbl;
};

// 0x0000000141530CD0
Object_141530CD0* sub_0000000141530CD0(Object_141530CD0* pObject, unsigned int nFlags) noexcept
{
    pObject->pVtbl = g_0000000141821D68;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
