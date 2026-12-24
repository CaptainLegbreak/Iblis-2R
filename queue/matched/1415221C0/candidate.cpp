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

struct Instance_1415221C0;
extern Instance_1415221C0* g_0000000141D23628;   // 0x0000000141D23628
void sub_00000001405F4490(char* pThis);   // 0x00000001405F4490
// iblis: differs this caller sets up only the object in rcx

// 0x00000001415221C0
void sub_00000001415221C0()
{
    Instance_1415221C0* pInstance = g_0000000141D23628;
    if (pInstance)
    {
        sub_00000001405F4490(reinterpret_cast<char*>(pInstance));
        GetAllocator()->Free(pInstance);
    }
}
