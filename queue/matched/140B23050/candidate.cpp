// iblis: eh:sc
// Scalar deleting destructor: runs the destructor, then frees the object when asked to.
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

struct Object_140B23050;
// The verified tree calls this address atexit; here it runs the object's destructor.
extern "C" int atexit(void (*pfnExit)());   // 0x0000000140B233E0

struct Object_140B23050
{
    char unk0x00[1];
};

// 0x0000000140B23050
Object_140B23050* sub_0000000140B23050(Object_140B23050* pObject, unsigned int nFlags) noexcept
{
    ((void (*)(Object_140B23050*))atexit)(pObject);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
