struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_14152F5D0
{
    char aData[0x8];
};

struct Array_14152F5D0
{
    Element_14152F5D0* pData;
    unsigned long long nCount;
    unsigned long long nCapacity;   // top bit set: storage not owned
};

struct Shared_1409564F0;
void sub_00000001409564F0(Shared_1409564F0** pFirst, Shared_1409564F0** pLast);   // 0x00000001409564F0
extern Array_14152F5D0 g_0000000141D64020;   // 0x0000000141D64020

// At-exit destructor of a global array.
// 0x000000014152F5D0
void sub_000000014152F5D0()
{
    sub_00000001409564F0((Shared_1409564F0**)g_0000000141D64020.pData, (Shared_1409564F0**)(g_0000000141D64020.pData + g_0000000141D64020.nCount));
    if (!(g_0000000141D64020.nCapacity & 0x8000000000000000ull))
    {
        void* pMemory = g_0000000141D64020.pData;
        sub_0000000140B3AC60()->Free(pMemory);
        g_0000000141D64020.pData = nullptr;
    }
}
