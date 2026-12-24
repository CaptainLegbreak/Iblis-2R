struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Growable array whose storage is freed only when it owns it (capacity not negative).
struct Buffer_140751D80
{
    void* pData;                    // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10, negative: storage not owned

    ~Buffer_140751D80()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_140751D80
{
    Buffer_140751D80 tFirst;        // 0x00
    char _unk0x18[0x10];
    Buffer_140751D80 tSecond;       // 0x28
    char _unk0x40[0x10];
    Buffer_140751D80 tThird;        // 0x50
};

// Destructor: frees the three owned buffers, last member first.
// 0x0000000140751D80
void sub_0000000140751D80(Object_140751D80* pThis)
{
    pThis->~Object_140751D80();
}
