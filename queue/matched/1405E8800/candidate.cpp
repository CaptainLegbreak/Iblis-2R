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
struct Buffer_1405E8800
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_1405E8800()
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
struct Optional_1405E8800
{
    union
    {
        T tValue;
    };
    bool bHasValue;

    ~Optional_1405E8800()
    {
        if (bHasValue)
            tValue.~T();
        bHasValue = false;
    }
};

// Inline storage that needs no destruction.
template <int N>
struct Inline_1405E8800
{
    char aData[N];
};

// A buffer and what follows it.
struct Entry_1405E8800
{
    Buffer_1405E8800 tBuffer;   // 0x00
    char aPad18[0x38];
};

struct Object_1405E8800
{
    char aPad00[0x10];
    Buffer_1405E8800 tFirst;                                      // 0x010
    char aPad28[0x40];
    Buffer_1405E8800 tSecond;                                     // 0x068
    Optional_1405E8800<Inline_1405E8800<0x108> > tOptional80;     // 0x080
    Buffer_1405E8800 tThird;                                      // 0x190
    char aPad1A8[0x40];
    Optional_1405E8800<Entry_1405E8800> tOptional1E8;             // 0x1E8
    Optional_1405E8800<Inline_1405E8800<0x10> > tOptional240;     // 0x240
};

// Destroys the object's members in reverse order.
// 0x00000001405E8800
void sub_00000001405E8800(Object_1405E8800* pThis)
{
    pThis->~Object_1405E8800();
}
