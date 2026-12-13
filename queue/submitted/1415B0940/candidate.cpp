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

struct Instance_1415B0940;
extern Instance_1415B0940* g_0000000141E128A8;   // 0x0000000141E128A8
void sub_0000000140663DD0(char* pThis);   // 0x0000000140663DD0
// iblis: differs this caller sets up only the object in rcx

// 0x00000001415B0940
void sub_00000001415B0940()
{
    Instance_1415B0940* pInstance = g_0000000141E128A8;
    if (pInstance)
    {
        sub_0000000140663DD0(reinterpret_cast<char*>(pInstance));
        GetAllocator()->Free(pInstance);
    }
}
