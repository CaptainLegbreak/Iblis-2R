struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1415B91D0
{
    char aData[0x8];
};

struct Array_1415B91D0
{
    Element_1415B91D0* pData;
    unsigned long long nCount;
    unsigned long long nCapacity;   // top bit set: storage not owned
};

void sub_00000001406D60B0(Element_1415B91D0* pBegin, Element_1415B91D0* pEnd);   // 0x00000001406D60B0
extern Array_1415B91D0 g_0000000141A89200;   // 0x0000000141A89200

// At-exit destructor of a global array.
// 0x00000001415B91D0
void sub_00000001415B91D0()
{
    sub_00000001406D60B0(g_0000000141A89200.pData, g_0000000141A89200.pData + g_0000000141A89200.nCount);
    if (!(g_0000000141A89200.nCapacity & 0x8000000000000000ull))
    {
        void* pMemory = g_0000000141A89200.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        g_0000000141A89200.pData = nullptr;
    }
}
