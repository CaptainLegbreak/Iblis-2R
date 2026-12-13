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
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

void sub_0000000141481270(void* pObject);   // 0x0000000141481270

struct Holder_141485850
{
    char aUnk000[0x10];
    void* pChild;   // 0x10
};

// 0x0000000141485850
void sub_0000000141485850(Holder_141485850* pHolder)
{
    void* pChild = pHolder->pChild;
    if (pChild)
    {
        sub_0000000141481270(pChild);
        GetAllocator()->Free(pChild);
    }
}
