struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct StaticArray_15B1280
{
    void* pData;            // 0x00
    char pad8[0x10 - 0x8];
    long long nCapacity;    // 0x10
    char pad18[0x28 - 0x18];
    bool bConstructed;      // 0x28
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern StaticArray_15B1280 g_0000000141E9C0C8;   // 0x0000000141E9C0C8

// 0x0000000141522B00
void sub_0000000141522B00()
{
    if (g_0000000141E9C0C8.bConstructed && g_0000000141E9C0C8.nCapacity >= 0)
    {
        void* pData = g_0000000141E9C0C8.pData;
        sub_0000000140B3AC60()->Free(pData);
    }
    g_0000000141E9C0C8.bConstructed = false;
}
