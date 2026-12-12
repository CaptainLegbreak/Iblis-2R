struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1415BAB70
{
    char aData[0x40];
};

struct Array_1415BAB70
{
    Element_1415BAB70* pData;
    unsigned long long nCount;
    long long nCapacity;   // top bit set: storage not owned
};

void sub_0000000140847010(Element_1415BAB70* pBegin, Element_1415BAB70* pEnd);   // 0x0000000140847010
extern Array_1415BAB70 g_0000000141E4B1F8;   // 0x0000000141E4B1F8

// At-exit destructor of a global array.
// 0x00000001415BAB70
void sub_00000001415BAB70()
{
    sub_0000000140847010(g_0000000141E4B1F8.pData, g_0000000141E4B1F8.pData + g_0000000141E4B1F8.nCount);
    if (g_0000000141E4B1F8.nCapacity >= 0)
    {
        void* pMemory = g_0000000141E4B1F8.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        g_0000000141E4B1F8.pData = nullptr;
    }
}
