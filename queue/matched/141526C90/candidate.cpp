struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RefCount_1404D9940;
struct SharedPtr_1404D9940
{
    void* pObject;                          // 0x00
    RefCount_1404D9940* pRep;               // 0x08
};

struct Array_141526C90
{
    SharedPtr_1404D9940* pData;
    unsigned long long nCount;
    unsigned long long nCapacity;   // top bit set: storage not owned
};

void sub_00000001404D9940(SharedPtr_1404D9940* pBegin, SharedPtr_1404D9940* pEnd);   // 0x00000001404D9940
extern Array_141526C90 g_00000001419561D0;   // 0x00000001419561D0

// At-exit destructor of a global array.
// 0x0000000141526C90
void sub_0000000141526C90()
{
    sub_00000001404D9940(g_00000001419561D0.pData, g_00000001419561D0.pData + g_00000001419561D0.nCount);
    if (!(g_00000001419561D0.nCapacity & 0x8000000000000000ull))
    {
        void* pMemory = g_00000001419561D0.pData;
        sub_0000000140B3AC60()->Free(pMemory);
        g_00000001419561D0.pData = nullptr;
    }
}
