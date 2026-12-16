struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Inner_141500DF0
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;

    ~Inner_141500DF0()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Outer_141500DF0
{
    char pad00[0x28];
    Inner_141500DF0 tInner;
    ~Outer_141500DF0();
};

// 0x0000000141500DF0
Outer_141500DF0::~Outer_141500DF0()
{
}
