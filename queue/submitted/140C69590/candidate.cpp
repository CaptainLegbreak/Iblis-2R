struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Inner_140C69590
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;

    ~Inner_140C69590()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Outer_140C69590
{
    void* pUnk00;
    Inner_140C69590 tInner;
    ~Outer_140C69590();
};

// 0x0000000140C69590
Outer_140C69590::~Outer_140C69590()
{
}
