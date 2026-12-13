struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Growable array whose storage is freed only when it owns it (capacity not negative).
struct Buffer_1404E4120
{
    void* pData;                    // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10, negative: storage not owned

    ~Buffer_1404E4120()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_1404E4120
{
    Buffer_1404E4120 tFirst;        // 0x00
    char _unk0x18[0x18];
    Buffer_1404E4120 tSecond;       // 0x30
    char _unk0x48[0x20];
    Buffer_1404E4120 tThird;        // 0x68
};

// Destructor: frees the three owned buffers, last member first.
// 0x00000001404E4120
void sub_00000001404E4120(Object_1404E4120* pThis)
{
    pThis->~Object_1404E4120();
}
