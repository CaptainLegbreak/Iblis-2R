struct Element_140834E10;
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1415BB7B0
{
    char aData[0xC0];
};

struct Array_1415BB7B0
{
    Element_1415BB7B0* pData;
    unsigned long long nCount;
    long long nCapacity;   // top bit set: storage not owned
};

void sub_0000000140834E10(Element_140834E10* pFirst, Element_140834E10* pLast);   // 0x0000000140834E10
extern Array_1415BB7B0 g_0000000141E4EC50;   // 0x0000000141E4EC50

// At-exit destructor of a global array.
// 0x00000001415BB7B0
void sub_00000001415BB7B0()
{
    sub_0000000140834E10(reinterpret_cast<Element_140834E10*>(g_0000000141E4EC50.pData), reinterpret_cast<Element_140834E10*>(g_0000000141E4EC50.pData + g_0000000141E4EC50.nCount));
    if (g_0000000141E4EC50.nCapacity >= 0)
    {
        void* pMemory = g_0000000141E4EC50.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        g_0000000141E4EC50.pData = nullptr;
    }
}
