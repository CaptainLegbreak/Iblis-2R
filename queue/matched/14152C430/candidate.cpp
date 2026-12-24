struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_14152C430
{
    char aData[0xE8];
};

struct Array_14152C430
{
    Element_14152C430* pData;
    unsigned long long nCount;
    long long nCapacity;   // top bit set: storage not owned
};

void sub_0000000140551860(Element_14152C430* pBegin, Element_14152C430* pEnd);   // 0x0000000140551860
extern Array_14152C430 g_0000000141D5BF28;   // 0x0000000141D5BF28

// At-exit destructor of a global array.
// 0x000000014152C430
void sub_000000014152C430()
{
    sub_0000000140551860(g_0000000141D5BF28.pData, g_0000000141D5BF28.pData + g_0000000141D5BF28.nCount);
    if (g_0000000141D5BF28.nCapacity >= 0)
    {
        void* pMemory = g_0000000141D5BF28.pData;
        sub_0000000140B3AC60()->Free(pMemory);
        g_0000000141D5BF28.pData = nullptr;
    }
}
