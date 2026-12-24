struct Element_1407C3CD0;
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_14152D010
{
    char aData[0xC0];
};

struct Array_14152D010
{
    Element_14152D010* pData;
    unsigned long long nCount;
    long long nCapacity;   // top bit set: storage not owned
};

void sub_00000001407C3CD0(Element_1407C3CD0* pFirst, Element_1407C3CD0* pLast);   // 0x00000001407C3CD0
extern Array_14152D010 g_0000000141D5F9A0;   // 0x0000000141D5F9A0

// At-exit destructor of a global array.
// 0x000000014152D010
void sub_000000014152D010()
{
    sub_00000001407C3CD0(reinterpret_cast<Element_1407C3CD0*>(g_0000000141D5F9A0.pData), reinterpret_cast<Element_1407C3CD0*>(g_0000000141D5F9A0.pData + g_0000000141D5F9A0.nCount));
    if (g_0000000141D5F9A0.nCapacity >= 0)
    {
        void* pMemory = g_0000000141D5F9A0.pData;
        sub_0000000140B3AC60()->Free(pMemory);
        g_0000000141D5F9A0.pData = nullptr;
    }
}
