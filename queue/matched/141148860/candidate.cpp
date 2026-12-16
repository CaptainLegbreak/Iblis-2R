struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Inner_141148860
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;

    ~Inner_141148860()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Outer_141148860
{
    void* pUnk00;
    void* pUnk08;
    Inner_141148860 tInner;
    ~Outer_141148860();
};

// 0x0000000141148860
Outer_141148860::~Outer_141148860()
{
}
