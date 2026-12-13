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

struct Instance_1415BB0D0;
extern Instance_1415BB0D0* g_000000014206B190;   // 0x000000014206B190
void sub_000000014088BB20(Instance_1415BB0D0* pInstance);   // 0x000000014088BB20

// 0x00000001415BB0D0
void sub_00000001415BB0D0()
{
    Instance_1415BB0D0* pInstance = g_000000014206B190;
    if (pInstance)
    {
        sub_000000014088BB20(pInstance);
        GetAllocator()->Free(pInstance);
    }
}
