struct SharedPtr_140548190;
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1415BB930
{
    char aData[0x10];
};

struct Array_1415BB930
{
    Element_1415BB930* pData;
    unsigned long long nCount;
    long long nCapacity;   // top bit set: storage not owned
};

void sub_0000000140548190(SharedPtr_140548190* pFirst, SharedPtr_140548190* pLast);   // 0x0000000140548190
extern Array_1415BB930 g_0000000141D0CCA0;   // 0x0000000141D0CCA0

// At-exit destructor of a global array.
// 0x00000001415BB930
void sub_00000001415BB930()
{
    sub_0000000140548190(reinterpret_cast<SharedPtr_140548190*>(g_0000000141D0CCA0.pData), reinterpret_cast<SharedPtr_140548190*>(g_0000000141D0CCA0.pData + g_0000000141D0CCA0.nCount));
    if (g_0000000141D0CCA0.nCapacity >= 0)
    {
        void* pMemory = g_0000000141D0CCA0.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        g_0000000141D0CCA0.pData = nullptr;
    }
}
