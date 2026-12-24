struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_140B99010
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140B99010()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// An optional value: destroyed if present, then marked empty.
template <class T>
struct Optional_140B99010
{
    union
    {
        T tValue;
    };
    bool bHasValue;

    ~Optional_140B99010()
    {
        if (bHasValue)
            tValue.~T();
        bHasValue = false;
    }
};

struct Pair_140B99010
{
    unsigned long long n0;
    unsigned long long n8;
    unsigned long long n10;
};

// A buffer and what follows it.
struct Entry_140B99010
{
    Buffer_140B99010 tBuffer;   // 0x00
    char aPad18[0x10];
};

struct Object_140B99010
{
    char aPad00[0x18];
    Buffer_140B99010 tFirst;                              // 0x18
    char aPad30[0x10];
    Buffer_140B99010 tSecond;                             // 0x40
    Optional_140B99010<Pair_140B99010> tOptional58;       // 0x58
    Optional_140B99010<Entry_140B99010> tOptional78;      // 0x78
    Optional_140B99010<unsigned long long> tOptionalA8;   // 0xA8
    Optional_140B99010<unsigned long long> tOptionalB8;   // 0xB8
    Optional_140B99010<unsigned long long> tOptionalC8;   // 0xC8
    Optional_140B99010<unsigned long long> tOptionalD8;   // 0xD8
};

// Destroys the object's members in reverse order.
// 0x0000000140B99010
void sub_0000000140B99010(Object_140B99010* pThis)
{
    pThis->~Object_140B99010();
}
