struct SharedPtr_1404D9940;
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_14152D190
{
    char aData[0x10];
};

struct Array_14152D190
{
    Element_14152D190* pData;
    unsigned long long nCount;
    long long nCapacity;   // top bit set: storage not owned
};

void sub_00000001404D9940(SharedPtr_1404D9940* pFirst, SharedPtr_1404D9940* pLast);   // 0x00000001404D9940
extern Array_14152D190 g_0000000141C1DAD0;   // 0x0000000141C1DAD0

// At-exit destructor of a global array.
// 0x000000014152D190
void sub_000000014152D190()
{
    sub_00000001404D9940(reinterpret_cast<SharedPtr_1404D9940*>(g_0000000141C1DAD0.pData), reinterpret_cast<SharedPtr_1404D9940*>(g_0000000141C1DAD0.pData + g_0000000141C1DAD0.nCount));
    if (g_0000000141C1DAD0.nCapacity >= 0)
    {
        void* pMemory = g_0000000141C1DAD0.pData;
        sub_0000000140B3AC60()->Free(pMemory);
        g_0000000141C1DAD0.pData = nullptr;
    }
}
