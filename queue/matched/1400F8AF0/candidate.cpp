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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
struct Object_1400F8AF0 { void* p0; void* p8; void* pBuffer; };
// 0x00000001400F8AF0
void sub_00000001400F8AF0(Object_1400F8AF0** ppObject)
{
    Object_1400F8AF0* pObject = *ppObject;
    if (pObject)
    {
        if (pObject->pBuffer)
            reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Free(pObject->pBuffer);
        GetAllocator()->Free(pObject);
    }
}
