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

struct Instance_14154A810;
extern Instance_14154A810* g_0000000141DCCFF8;   // 0x0000000141DCCFF8
void sub_0000000140BBB820(Instance_14154A810* pInstance);   // 0x0000000140BBB820

// 0x000000014154A810
void sub_000000014154A810()
{
    Instance_14154A810* pInstance = g_0000000141DCCFF8;
    if (pInstance)
    {
        sub_0000000140BBB820(pInstance);
        GetAllocator()->Free(pInstance);
    }
}
