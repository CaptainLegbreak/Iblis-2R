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

void sub_00000001413F2C20(void* pObject);   // 0x00000001413F2C20

struct Holder_1413F7200
{
    char aUnk000[0x10];
    void* pChild;   // 0x10
};

// 0x00000001413F7200
void sub_00000001413F7200(Holder_1413F7200* pHolder)
{
    void* pChild = pHolder->pChild;
    if (pChild)
    {
        sub_00000001413F2C20(pChild);
        GetAllocator()->Free(pChild);
    }
}
