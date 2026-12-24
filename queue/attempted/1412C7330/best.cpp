struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);
    }
    return g_0000000141E3F510;
}

struct __std_exception_data
{
    const char* _What;
    bool _DoFree;
};
extern "C" void __cdecl __std_exception_destroy(__std_exception_data* pData);
extern const char g_0000000141557A80[];   // 0x0000000141557A80

struct Exception_1412C7330
{
    const void* pVtbl;                      // 0x00
    __std_exception_data tData;             // 0x08
};

// Scalar deleting destructor of an exception class (compiler-made in the original): resets the vtable, releases
// the message, then frees the object when asked to.
// 0x00000001412C7330
Exception_1412C7330* sub_00000001412C7330(Exception_1412C7330* pObject, unsigned int nFlags) noexcept
{
    pObject->pVtbl = g_0000000141557A80;
    __std_exception_destroy(&pObject->tData);
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
