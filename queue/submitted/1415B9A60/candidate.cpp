struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1415B9A60
{
    char aData[0x158];
};

struct Array_1415B9A60
{
    Element_1415B9A60* pData;
    unsigned long long nCount;
    unsigned long long nCapacity;   // top bit set: storage not owned
};

void sub_00000001407C08B0(Element_1415B9A60* pBegin, Element_1415B9A60* pEnd);   // 0x00000001407C08B0
extern Array_1415B9A60 g_0000000141D09800;   // 0x0000000141D09800

// At-exit destructor of a global array.
// 0x00000001415B9A60
void sub_00000001415B9A60()
{
    sub_00000001407C08B0(g_0000000141D09800.pData, g_0000000141D09800.pData + g_0000000141D09800.nCount);
    if (!(g_0000000141D09800.nCapacity & 0x8000000000000000ull))
    {
        void* pMemory = g_0000000141D09800.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        g_0000000141D09800.pData = nullptr;
    }
}
