// Destroys three arrays in reverse order: each frees its storage through the engine allocator when it owns it
// (capacity's top bit clear) and clears the pointer.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_0000000140A370A0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Array_0000000140A370A0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = 0;
        }
    }
};

struct Arrays_0000000140A370A0
{
    Array_0000000140A370A0 tFirst;          // 0x00
    Array_0000000140A370A0 tSecond;         // 0x18
    Array_0000000140A370A0 tThird;          // 0x30

    ~Arrays_0000000140A370A0();
};

// 0x0000000140A370A0
Arrays_0000000140A370A0::~Arrays_0000000140A370A0()
{
}
