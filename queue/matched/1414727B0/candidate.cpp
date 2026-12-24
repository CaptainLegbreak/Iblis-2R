struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Inner_1414727B0
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;

    ~Inner_1414727B0()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Outer_1414727B0
{
    char pad00[0x28];
    Inner_1414727B0 tInner;
    ~Outer_1414727B0();
};

// 0x00000001414727B0
Outer_1414727B0::~Outer_1414727B0()
{
}
