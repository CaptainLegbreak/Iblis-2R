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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Instance_14152C930;
extern Instance_14152C930* g_0000000141F7BB80;   // 0x0000000141F7BB80
void sub_000000014081A720(Instance_14152C930* pInstance);   // 0x000000014081A720

// 0x000000014152C930
void sub_000000014152C930()
{
    Instance_14152C930* pInstance = g_0000000141F7BB80;
    if (pInstance)
    {
        sub_000000014081A720(pInstance);
        GetAllocator()->Free(pInstance);
    }
}
