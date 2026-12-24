struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_1405E21C0
{
    char aData[0x98];
};

struct Array_141527BA0
{
    Element_1405E21C0* pData;
    unsigned long long nCount;
    unsigned long long nCapacity;   // top bit set: storage not owned
};

void sub_00000001405E21C0(Element_1405E21C0* pFirst, Element_1405E21C0* pLast);   // 0x00000001405E21C0
extern Array_141527BA0 g_0000000141997420;   // 0x0000000141997420

// At-exit destructor of a global array.
// 0x0000000141527BA0
void sub_0000000141527BA0()
{
    sub_00000001405E21C0(g_0000000141997420.pData, g_0000000141997420.pData + g_0000000141997420.nCount);
    if (!(g_0000000141997420.nCapacity & 0x8000000000000000ull))
    {
        void* pMemory = g_0000000141997420.pData;
        sub_0000000140B3AC60()->Free(pMemory);
        g_0000000141997420.pData = nullptr;
    }
}
