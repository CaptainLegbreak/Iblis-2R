struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_1415BDD70
{
    char aData[0x8];
};

struct Array_1415BDD70
{
    Element_1415BDD70* pData;
    unsigned long long nCount;
    unsigned long long nCapacity;   // top bit set: storage not owned
};

struct Shared_1409C9100;
void sub_00000001409C9100(Shared_1409C9100** pFirst, Shared_1409C9100** pLast);   // 0x00000001409C9100
extern Array_1415BDD70 g_0000000141E532D0;   // 0x0000000141E532D0

// At-exit destructor of a global array.
// 0x00000001415BDD70
void sub_00000001415BDD70()
{
    sub_00000001409C9100((Shared_1409C9100**)g_0000000141E532D0.pData, (Shared_1409C9100**)(g_0000000141E532D0.pData + g_0000000141E532D0.nCount));
    if (!(g_0000000141E532D0.nCapacity & 0x8000000000000000ull))
    {
        void* pMemory = g_0000000141E532D0.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        g_0000000141E532D0.pData = nullptr;
    }
}
