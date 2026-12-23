// iblis: eh:sc
// Scalar deleting destructor: closes the handle it holds.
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

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject) noexcept(false);
extern void* g_0000000141776BC0[];   // 0x0000000141776BC0
// iblis: differs this unit's own view of the types; same registers and sizes
extern const char g_0000000141776B80[];   // 0x0000000141776B80

struct Object_140B28A20
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x10];
    void* hObject;                          // 0x18
    void Destroy() noexcept
    {
        pVtbl = (const char*)g_0000000141776BC0;
        CloseHandle(hObject);
        pVtbl = g_0000000141776B80;
    }
};

// 0x0000000140B28A20
Object_140B28A20* sub_0000000140B28A20(Object_140B28A20* pObject, unsigned int nFlags) noexcept
{
    pObject->Destroy();
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
