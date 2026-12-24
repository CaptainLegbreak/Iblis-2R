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

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject) noexcept(false);
extern void* g_0000000141689928[];   // 0x0000000141689928
extern const char g_0000000141689998[];   // 0x0000000141689998

struct Object_140AAEA20
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x10];
    void* hObject;                          // 0x18
    void Destroy() noexcept
    {
        pVtbl = (const char*)g_0000000141689928;
        CloseHandle(hObject);
        pVtbl = g_0000000141689998;
    }
};

// 0x0000000140AAEA20
Object_140AAEA20* sub_0000000140AAEA20(Object_140AAEA20* pObject, unsigned int nFlags) noexcept
{
    pObject->Destroy();
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
