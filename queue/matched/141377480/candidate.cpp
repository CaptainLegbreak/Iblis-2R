struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Inner_141377480
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;

    ~Inner_141377480()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Outer_141377480
{
    void* pUnk00;
    Inner_141377480 tInner;
};

// 0x0000000141377480
void sub_0000000141377480(void* pUnused, Outer_141377480 tObj)
{
}
