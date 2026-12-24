struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_14152B2F0
{
    char aData[0x158];
};

struct Array_14152B2F0
{
    Element_14152B2F0* pData;
    unsigned long long nCount;
    unsigned long long nCapacity;   // top bit set: storage not owned
};

void sub_0000000140750080(Element_14152B2F0* pBegin, Element_14152B2F0* pEnd);   // 0x0000000140750080
extern Array_14152B2F0 g_0000000141C1A600;   // 0x0000000141C1A600

// At-exit destructor of a global array.
// 0x000000014152B2F0
void sub_000000014152B2F0()
{
    sub_0000000140750080(g_0000000141C1A600.pData, g_0000000141C1A600.pData + g_0000000141C1A600.nCount);
    if (!(g_0000000141C1A600.nCapacity & 0x8000000000000000ull))
    {
        void* pMemory = g_0000000141C1A600.pData;
        sub_0000000140B3AC60()->Free(pMemory);
        g_0000000141C1A600.pData = nullptr;
    }
}
