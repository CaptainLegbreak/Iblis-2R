struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_14152C3D0
{
    char aData[0x40];
};

struct Array_14152C3D0
{
    Element_14152C3D0* pData;
    unsigned long long nCount;
    long long nCapacity;   // top bit set: storage not owned
};

void sub_00000001407D5ED0(Element_14152C3D0* pBegin, Element_14152C3D0* pEnd);   // 0x00000001407D5ED0
extern Array_14152C3D0 g_0000000141D5BF48;   // 0x0000000141D5BF48

// At-exit destructor of a global array.
// 0x000000014152C3D0
void sub_000000014152C3D0()
{
    sub_00000001407D5ED0(g_0000000141D5BF48.pData, g_0000000141D5BF48.pData + g_0000000141D5BF48.nCount);
    if (g_0000000141D5BF48.nCapacity >= 0)
    {
        void* pMemory = g_0000000141D5BF48.pData;
        sub_0000000140B3AC60()->Free(pMemory);
        g_0000000141D5BF48.pData = nullptr;
    }
}
