struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Inner_1413488F0
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;

    ~Inner_1413488F0()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Outer_1413488F0
{
    void* pUnk00;
    Inner_1413488F0 tInner;
};

// 0x00000001413488F0
void sub_00000001413488F0(void* pUnused, Outer_1413488F0 tObj)
{
}
