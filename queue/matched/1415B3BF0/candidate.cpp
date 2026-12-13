struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1415B3BF0
{
    char aData[0x540];
};

struct Array_1415B3BF0
{
    Element_1415B3BF0* pData;
    unsigned long long nCount;
    unsigned long long nCapacity;   // top bit set: storage not owned
};

void sub_00000001404CA580(Element_1415B3BF0* pBegin, Element_1415B3BF0* pEnd);   // 0x00000001404CA580
extern Array_1415B3BF0 g_00000001419F9630;   // 0x00000001419F9630

// At-exit destructor of a global array.
// 0x00000001415B3BF0
void sub_00000001415B3BF0()
{
    sub_00000001404CA580(g_00000001419F9630.pData, g_00000001419F9630.pData + g_00000001419F9630.nCount);
    if (!(g_00000001419F9630.nCapacity & 0x8000000000000000ull))
    {
        void* pMemory = g_00000001419F9630.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        g_00000001419F9630.pData = nullptr;
    }
}
