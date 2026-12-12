struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct BlzString_1415AF820
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;
};

extern BlzString_1415AF820 g_00000001419E67E0;   // 0x00000001419E67E0

// 0x00000001415AF820
void sub_00000001415AF820()
{
    if (!g_00000001419E67E0.bNotOwned)
    {
        sub_0000000140BB4BD0()->Free(g_00000001419E67E0.pData);
    }
}
