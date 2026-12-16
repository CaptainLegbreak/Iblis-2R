struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_140658140
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140658140()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// An optional value: destroyed if present, then marked empty.
template <class T>
struct Optional_140658140
{
    union
    {
        T tValue;
    };
    bool bHasValue;

    ~Optional_140658140()
    {
        if (bHasValue)
            tValue.~T();
        bHasValue = false;
    }
};

// Inline storage that needs no destruction.
template <int N>
struct Inline_140658140
{
    char aData[N];
};

// A buffer and what follows it.
struct Entry_140658140
{
    Buffer_140658140 tBuffer;   // 0x00
    char aPad18[0x38];
};

struct Object_140658140
{
    char aPad00[0x10];
    Buffer_140658140 tFirst;                                      // 0x010
    char aPad28[0x40];
    Buffer_140658140 tSecond;                                     // 0x068
    Optional_140658140<Inline_140658140<0x108> > tOptional80;     // 0x080
    Buffer_140658140 tThird;                                      // 0x190
    char aPad1A8[0x40];
    Optional_140658140<Entry_140658140> tOptional1E8;             // 0x1E8
    Optional_140658140<Inline_140658140<0x10> > tOptional240;     // 0x240
};

// Destroys the object's members in reverse order.
// 0x0000000140658140
void sub_0000000140658140(Object_140658140* pThis)
{
    pThis->~Object_140658140();
}
