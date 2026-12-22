struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RefCount_140548190;
struct SharedPtr_140548190
{
    void* pObject;                          // 0x00
    RefCount_140548190* pRep;               // 0x08
};

struct Array_1415B5410
{
    SharedPtr_140548190* pData;
    unsigned long long nCount;
    unsigned long long nCapacity;   // top bit set: storage not owned
};

void sub_0000000140548190(SharedPtr_140548190* pBegin, SharedPtr_140548190* pEnd);   // 0x0000000140548190
extern Array_1415B5410 g_0000000141A453C0;   // 0x0000000141A453C0

// At-exit destructor of a global array.
// 0x00000001415B5410
void sub_00000001415B5410()
{
    sub_0000000140548190(g_0000000141A453C0.pData, g_0000000141A453C0.pData + g_0000000141A453C0.nCount);
    if (!(g_0000000141A453C0.nCapacity & 0x8000000000000000ull))
    {
        void* pMemory = g_0000000141A453C0.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        g_0000000141A453C0.pData = nullptr;
    }
}
