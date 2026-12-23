struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1415B17B0
{
    char aData[0x34];
};

struct Array_1415B17B0
{
    Element_1415B17B0* pData;
    unsigned long long nCount;
    unsigned long long nCapacity;   // top bit set: storage not owned
};

void sub_00000001401ADEB0(Element_1415B17B0* pBegin, Element_1415B17B0* pEnd);   // 0x00000001401ADEB0
struct Entry_00000001419EBAE0;
extern Entry_00000001419EBAE0* g_00000001419EBAE0;   // 0x00000001419EBAE0

// At-exit destructor of a global array.
// 0x00000001415B17B0
void sub_00000001415B17B0()
{
    sub_00000001401ADEB0((*(Array_1415B17B0*)&g_00000001419EBAE0).pData, (*(Array_1415B17B0*)&g_00000001419EBAE0).pData + (*(Array_1415B17B0*)&g_00000001419EBAE0).nCount);
    if (!((*(Array_1415B17B0*)&g_00000001419EBAE0).nCapacity & 0x8000000000000000ull))
    {
        void* pMemory = (*(Array_1415B17B0*)&g_00000001419EBAE0).pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        (*(Array_1415B17B0*)&g_00000001419EBAE0).pData = nullptr;
    }
}
