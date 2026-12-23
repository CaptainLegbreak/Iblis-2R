struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1415B8430
{
    char aData[0x158];
};

struct Array_1415B8430
{
    Element_1415B8430* pData;
    unsigned long long nCount;
    long long nCapacity;   // top bit set: storage not owned
};

void sub_00000001406AEC20(Element_1415B8430* pBegin, Element_1415B8430* pEnd);   // 0x00000001406AEC20
struct Array_1406AE5D0;
void sub_00000001406AE5D0(Array_1406AE5D0* pArray);   // 0x00000001406AE5D0
extern char g_0000000142062AB8[];   // 0x0000000142062AB8
extern Array_1415B8430 g_0000000142062AD0;   // 0x0000000142062AD0

// At-exit destructor of a global array.
// 0x00000001415B8430
void sub_00000001415B8430()
{
    sub_00000001406AEC20(g_0000000142062AD0.pData, g_0000000142062AD0.pData + g_0000000142062AD0.nCount);
    if (g_0000000142062AD0.nCapacity >= 0)
    {
        void* pMemory = g_0000000142062AD0.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        g_0000000142062AD0.pData = nullptr;
    }
    sub_00000001406AE5D0((Array_1406AE5D0*)g_0000000142062AB8);
}
