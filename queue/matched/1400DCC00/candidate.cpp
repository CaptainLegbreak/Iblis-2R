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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
struct Object_1400DCC00 { void* p0; void* p8; void* pBuffer; };
// 0x00000001400DCC00
void sub_00000001400DCC00(Object_1400DCC00** ppObject)
{
    Object_1400DCC00* pObject = *ppObject;
    if (pObject)
    {
        if (pObject->pBuffer)
            reinterpret_cast<IAllocator*>((char*)&g_0000000141998D18)->Free(pObject->pBuffer);
        GetAllocator()->Free(pObject);
    }
}
