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

struct __std_exception_data;
extern "C" void __std_exception_destroy(__std_exception_data* pData) noexcept;   // 0x0000000141570F54
extern void* g_00000001415E5A80[];   // 0x00000001415E5A80
// iblis: differs this unit's own view of the types; same registers and sizes

struct Object_140B18DF0
{
    const void* pVtbl;                      // 0x00
    char aData[0x10];                       // 0x08
};

// 0x0000000140B18DF0
Object_140B18DF0* sub_0000000140B18DF0(Object_140B18DF0* pObject, unsigned int nFlags) noexcept
{
    pObject->pVtbl = (const char*)g_00000001415E5A80;
    __std_exception_destroy((__std_exception_data*)pObject->aData);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
