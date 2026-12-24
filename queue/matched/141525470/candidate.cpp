struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_141525470
{
    char aData[0x540];
};

struct Array_141525470
{
    Element_141525470* pData;
    unsigned long long nCount;
    unsigned long long nCapacity;   // top bit set: storage not owned
};

void sub_000000014047E150(Element_141525470* pBegin, Element_141525470* pEnd);   // 0x000000014047E150
extern Array_141525470 g_000000014190A440;   // 0x000000014190A440

// At-exit destructor of a global array.
// 0x0000000141525470
void sub_0000000141525470()
{
    sub_000000014047E150(g_000000014190A440.pData, g_000000014190A440.pData + g_000000014190A440.nCount);
    if (!(g_000000014190A440.nCapacity & 0x8000000000000000ull))
    {
        void* pMemory = g_000000014190A440.pData;
        sub_0000000140B3AC60()->Free(pMemory);
        g_000000014190A440.pData = nullptr;
    }
}
