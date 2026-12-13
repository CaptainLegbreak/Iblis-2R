struct PoolAllocator_15B2CC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Pool_15B2CC0
{
    PoolAllocator_15B2CC0* pAllocator;  // 0x00
    char pad8[0x78 - 0x8];
    void* pMemory;          // 0x78
    char pad80[0x84 - 0x80];
    int nCount;             // 0x84
    char pad88[0x94 - 0x88];
    int nState;             // 0x94
};

void sub_0000000140BC7C80(Pool_15B2CC0* pPool);   // 0x0000000140BC7C80
// iblis: differs takes the pool object; this unit names its layout as a pool
extern Pool_15B2CC0 g_0000000141E14D20;   // 0x0000000141E14D20

// 0x00000001415B2C20
void sub_00000001415B2C20()
{
    g_0000000141E14D20.nState = 0;
    sub_0000000140BC7C80(&g_0000000141E14D20);
    if (g_0000000141E14D20.pMemory)
    {
        g_0000000141E14D20.pAllocator->Free(g_0000000141E14D20.pMemory);
        g_0000000141E14D20.pMemory = nullptr;
    }
    g_0000000141E14D20.nCount = 0;
}
