struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_141529CC0
{
    char aData[0x138];
};

struct Array_141529CC0
{
    Element_141529CC0* pData;
    unsigned long long nCount;
    long long nCapacity;   // top bit set: storage not owned
};

void sub_000000014063F420(Element_141529CC0* pBegin, Element_141529CC0* pEnd);   // 0x000000014063F420
struct Array_14063EE10;
void sub_000000014063EE10(Array_14063EE10* pArray);   // 0x000000014063EE10
extern Array_14063EE10 g_0000000141F736E8;   // 0x0000000141F736E8
extern Array_141529CC0 g_0000000141F73700;   // 0x0000000141F73700

// At-exit destructor of a global array.
// 0x0000000141529CC0
void sub_0000000141529CC0()
{
    sub_000000014063F420(g_0000000141F73700.pData, g_0000000141F73700.pData + g_0000000141F73700.nCount);
    if (g_0000000141F73700.nCapacity >= 0)
    {
        void* pMemory = g_0000000141F73700.pData;
        sub_0000000140B3AC60()->Free(pMemory);
        g_0000000141F73700.pData = nullptr;
    }
    sub_000000014063EE10(&g_0000000141F736E8);
}
