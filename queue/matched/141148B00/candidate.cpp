// The destructor of an object holding three arrays: each frees its buffer unless the storage is not owned.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_141148B00
{
    void* pData;                    // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10, negative: storage not owned

    ~Array_141148B00()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_141148B00
{
    Array_141148B00 tFirst;         // 0x00
    char pad18[0x38 - 0x18];
    Array_141148B00 tSecond;        // 0x38
    char pad50[0x68 - 0x50];
    Array_141148B00 tThird;         // 0x68

    ~Object_141148B00();
};

// 0x0000000141148B00
Object_141148B00::~Object_141148B00()
{
}
