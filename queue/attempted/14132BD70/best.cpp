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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct __std_exception_data
{
    const char* _What;
    bool _DoFree;
};
extern "C" void __cdecl __std_exception_destroy(__std_exception_data* pData);
extern const char g_00000001415E5A80[];   // 0x00000001415E5A80

struct Exception_14132BD70
{
    const void* pVtbl;                      // 0x00
    __std_exception_data tData;             // 0x08
};

// Scalar deleting destructor of an exception class (compiler-made in the original): resets the vtable, releases
// the message, then frees the object when asked to.
// 0x000000014132BD70
Exception_14132BD70* sub_000000014132BD70(Exception_14132BD70* pObject, unsigned int nFlags) noexcept
{
    pObject->pVtbl = g_00000001415E5A80;
    __std_exception_destroy(&pObject->tData);
    if (nFlags & 1)
    {
        GetAllocator()->Free(pObject);
    }
    return pObject;
}
