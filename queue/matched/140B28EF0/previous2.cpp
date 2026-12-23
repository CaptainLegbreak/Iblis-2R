// iblis: eh:sc
// Scalar deleting destructor: frees its memory, then closes the file mapping at 0x18.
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

extern const char g_0000000141776B88[];   // 0x0000000141776B88
extern void* g_0000000141776BC0[];   // 0x0000000141776BC0
// iblis: differs this unit's own view of the types; same registers and sizes
extern const char g_0000000141776B80[];   // 0x0000000141776B80
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject) noexcept(false);
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* pMemory, unsigned long long nSize, unsigned long nType) noexcept(false);
struct Table_140B28EF0
{
    void* aSlots[5];
    void (*pfnUnmap)(void* pThis, void* pView);
};
struct Mapping_140B28EF0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x10];
    void* hMapping;                         // 0x18
    char unk0x20[8];
    void* pView;                            // 0x28

    void Destroy() noexcept
    {
        pVtbl = (const char*)g_0000000141776BC0;
        CloseHandle(hMapping);
        pVtbl = g_0000000141776B80;
    }
};

struct Object_140B28EF0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x10];
    Mapping_140B28EF0 tMapping;           // 0x18
    void* pMemory;                          // 0x48

    void Destroy() noexcept
    {
        pVtbl = g_0000000141776B88;
        VirtualFree(pMemory, 0, 0x8000);
        (*(Table_140B28EF0**)&tMapping)->pfnUnmap(&tMapping, tMapping.pView);
        tMapping.Destroy();
        pVtbl = g_0000000141776B80;
    }
};

// 0x0000000140B28EF0
Object_140B28EF0* sub_0000000140B28EF0(Object_140B28EF0* pObject, unsigned int nFlags) noexcept
{
    pObject->Destroy();
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
