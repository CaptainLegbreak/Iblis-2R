// iblis: eh:sc
// Scalar deleting destructor: an exception object of the C++ runtime.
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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        _ReadWriteBarrier();   // non-original: keeps the two stores in this order
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct __std_exception_data;
extern "C" void __std_exception_destroy(__std_exception_data* pData) noexcept;   // 0x00000001414E2914
extern void* g_0000000141557A80[];   // 0x0000000141557A80

struct Object_140A9F060
{
    const void* pVtbl;                      // 0x00
    char aData[0x10];                       // 0x08
};

// 0x0000000140A9F060
Object_140A9F060* sub_0000000140A9F060(Object_140A9F060* pObject, unsigned int nFlags) noexcept
{
    pObject->pVtbl = (const char*)g_0000000141557A80;
    __std_exception_destroy((__std_exception_data*)pObject->aData);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
