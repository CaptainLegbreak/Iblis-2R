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

struct Object_140AA9180;
// The verified tree calls this address atexit; here it runs the object's destructor.
extern "C" int atexit(void (*pfnExit)());   // 0x0000000140AA9510

struct Object_140AA9180
{
    char unk0x00[1];
};

// 0x0000000140AA9180
Object_140AA9180* sub_0000000140AA9180(Object_140AA9180* pObject, unsigned int nFlags) noexcept
{
    ((void (*)(Object_140AA9180*))atexit)(pObject);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
