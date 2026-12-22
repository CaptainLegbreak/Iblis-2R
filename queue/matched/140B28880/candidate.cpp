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
extern const char g_0000000141776B80[];   // 0x0000000141776B80
struct Object_140B28880
{
    const void* pVtbl;
};

// 0x0000000140B28880
Object_140B28880* sub_0000000140B28880(Object_140B28880* pObject, unsigned int nFlags) noexcept
{
    pObject->pVtbl = g_0000000141776B80;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
