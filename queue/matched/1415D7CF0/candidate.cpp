struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct StaticArray_415D7CF0
{
    void* pData;            // 0x00
    char pad8[0x10 - 0x8];
    long long nCapacity;    // 0x10
    char pad18[0x28 - 0x18];
    bool bConstructed;      // 0x28
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern StaticArray_415D7CF0 g_0000000141EAB2E0;   // 0x0000000141EAB2E0

// 0x00000001415D7CF0
void sub_00000001415D7CF0()
{
    if (g_0000000141EAB2E0.bConstructed && g_0000000141EAB2E0.nCapacity >= 0)
    {
        void* pData = g_0000000141EAB2E0.pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
    g_0000000141EAB2E0.bConstructed = false;
}
