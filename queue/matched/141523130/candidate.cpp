struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_141523130
{
    char aData[0x28];
};

struct Array_141523130
{
    Element_141523130* pData;
    unsigned long long nCount;
    long long nCapacity;   // top bit set: storage not owned
};

void sub_00000001401742E0(Element_141523130* pBegin, Element_141523130* pEnd);   // 0x00000001401742E0
extern Array_141523130 g_0000000141D25770;   // 0x0000000141D25770

// At-exit destructor of a global array.
// 0x0000000141523130
void sub_0000000141523130()
{
    sub_00000001401742E0(g_0000000141D25770.pData, g_0000000141D25770.pData + g_0000000141D25770.nCount);
    if (g_0000000141D25770.nCapacity >= 0)
    {
        void* pMemory = g_0000000141D25770.pData;
        sub_0000000140B3AC60()->Free(pMemory);
        g_0000000141D25770.pData = nullptr;
    }
}
