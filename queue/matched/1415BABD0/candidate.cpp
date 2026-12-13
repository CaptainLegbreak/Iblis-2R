struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1415BABD0
{
    char aData[0xE8];
};

struct Array_1415BABD0
{
    Element_1415BABD0* pData;
    unsigned long long nCount;
    long long nCapacity;   // top bit set: storage not owned
};

void sub_00000001405C02D0(Element_1415BABD0* pBegin, Element_1415BABD0* pEnd);   // 0x00000001405C02D0
extern Array_1415BABD0 g_0000000141E4B1D8;   // 0x0000000141E4B1D8

// At-exit destructor of a global array.
// 0x00000001415BABD0
void sub_00000001415BABD0()
{
    sub_00000001405C02D0(g_0000000141E4B1D8.pData, g_0000000141E4B1D8.pData + g_0000000141E4B1D8.nCount);
    if (g_0000000141E4B1D8.nCapacity >= 0)
    {
        void* pMemory = g_0000000141E4B1D8.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        g_0000000141E4B1D8.pData = nullptr;
    }
}
