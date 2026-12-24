struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Inner_1405FF370
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;

    ~Inner_1405FF370()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Outer_1405FF370
{
    void* pUnk00;
    Inner_1405FF370 tInner;
    ~Outer_1405FF370();
};

// 0x00000001405FF370
Outer_1405FF370::~Outer_1405FF370()
{
}
