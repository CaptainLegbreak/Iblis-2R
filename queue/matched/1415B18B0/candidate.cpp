struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1415B18B0
{
    char aData[0x28];
};

struct Array_1415B18B0
{
    Element_1415B18B0* pData;
    unsigned long long nCount;
    long long nCapacity;   // top bit set: storage not owned
};

void sub_00000001401B1C30(Element_1415B18B0* pBegin, Element_1415B18B0* pEnd);   // 0x00000001401B1C30
extern Array_1415B18B0 g_0000000141E149F0;   // 0x0000000141E149F0

// At-exit destructor of a global array.
// 0x00000001415B18B0
void sub_00000001415B18B0()
{
    sub_00000001401B1C30(g_0000000141E149F0.pData, g_0000000141E149F0.pData + g_0000000141E149F0.nCount);
    if (g_0000000141E149F0.nCapacity >= 0)
    {
        void* pMemory = g_0000000141E149F0.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        g_0000000141E149F0.pData = nullptr;
    }
}
