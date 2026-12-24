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
struct Buffer_140B90780
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140B90780()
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
struct Optional_140B90780
{
    union
    {
        T tValue;
    };
    bool bHasValue;

    ~Optional_140B90780()
    {
        if (bHasValue)
            tValue.~T();
        bHasValue = false;
    }
};

// Inline storage that needs no destruction.
template <int N>
struct Inline_140B90780
{
    int anData[N];
};

// A buffer after a header.
struct EntryA_140B90780
{
    char aPad00[0x10];
    Buffer_140B90780 tBuffer;   // 0x10
    char aPad28[0x38];
};

// A buffer and what follows it.
template <int N>
struct EntryB_140B90780
{
    Buffer_140B90780 tBuffer;   // 0x00
    char aPad18[N];
};

struct Object_140B90780
{
    Optional_140B90780<EntryA_140B90780> tFirst;                 // 0x000
    Optional_140B90780<EntryB_140B90780<0x38> > tSecond;         // 0x068
    Optional_140B90780<Inline_140B90780<8> > tThird;             // 0x0C0
    Optional_140B90780<EntryB_140B90780<0x100> > tFourth;        // 0x0E8
    Optional_140B90780<Inline_140B90780<3> > tFifth;             // 0x208
};

// Destroys the object's members in reverse order.
// 0x0000000140B90780
void sub_0000000140B90780(Object_140B90780* pThis)
{
    pThis->~Object_140B90780();
}
