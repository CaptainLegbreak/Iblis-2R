struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Inner_1412C1B40
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;

    ~Inner_1412C1B40()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Outer_1412C1B40
{
    void* pUnk00;
    Inner_1412C1B40 tInner;
};

// 0x00000001412C1B40
void sub_00000001412C1B40(void* pUnused, Outer_1412C1B40 tObj)
{
}
