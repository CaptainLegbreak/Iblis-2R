struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_141523030
{
    char aData[0x34];
};

struct Array_141523030
{
    Element_141523030* pData;
    unsigned long long nCount;
    unsigned long long nCapacity;   // top bit set: storage not owned
};

void sub_0000000140170560(Element_141523030* pBegin, Element_141523030* pEnd);   // 0x0000000140170560
struct Entry_00000001418FCA70;
extern Entry_00000001418FCA70* g_00000001418FCA70;   // 0x00000001418FCA70

// At-exit destructor of a global array.
// 0x0000000141523030
void sub_0000000141523030()
{
    sub_0000000140170560((*(Array_141523030*)&g_00000001418FCA70).pData, (*(Array_141523030*)&g_00000001418FCA70).pData + (*(Array_141523030*)&g_00000001418FCA70).nCount);
    if (!((*(Array_141523030*)&g_00000001418FCA70).nCapacity & 0x8000000000000000ull))
    {
        void* pMemory = (*(Array_141523030*)&g_00000001418FCA70).pData;
        sub_0000000140B3AC60()->Free(pMemory);
        (*(Array_141523030*)&g_00000001418FCA70).pData = nullptr;
    }
}
