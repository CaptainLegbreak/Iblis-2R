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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Instance_1415D9030;
extern Instance_1415D9030* g_0000000141EBC3A8;   // 0x0000000141EBC3A8
void sub_0000000140C36830(Instance_1415D9030* pInstance);   // 0x0000000140C36830

// 0x00000001415D9030
void sub_00000001415D9030()
{
    Instance_1415D9030* pInstance = g_0000000141EBC3A8;
    if (pInstance)
    {
        sub_0000000140C36830(pInstance);
        GetAllocator()->Free(pInstance);
    }
}
