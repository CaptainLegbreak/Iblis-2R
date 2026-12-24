struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_14152AA60
{
    char aData[0x8];
};

struct Array_14152AA60
{
    Element_14152AA60* pData;
    unsigned long long nCount;
    unsigned long long nCapacity;   // top bit set: storage not owned
};

void sub_0000000140666480(void** ppFirst, void** ppLast);   // 0x0000000140666480
extern Array_14152AA60 g_000000014199A000;   // 0x000000014199A000

// At-exit destructor of a global array.
// 0x000000014152AA60
void sub_000000014152AA60()
{
    sub_0000000140666480((void**)g_000000014199A000.pData, (void**)(g_000000014199A000.pData + g_000000014199A000.nCount));
    if (!(g_000000014199A000.nCapacity & 0x8000000000000000ull))
    {
        void* pMemory = g_000000014199A000.pData;
        sub_0000000140B3AC60()->Free(pMemory);
        g_000000014199A000.pData = nullptr;
    }
}
