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
struct Buffer_140C0B450
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140C0B450()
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
struct Optional_140C0B450
{
    union
    {
        T tValue;
    };
    bool bHasValue;

    ~Optional_140C0B450()
    {
        if (bHasValue)
            tValue.~T();
        bHasValue = false;
    }
};

// Inline storage that needs no destruction.
template <int N>
struct Inline_140C0B450
{
    int anData[N];
};

// A buffer after a header.
struct EntryA_140C0B450
{
    char aPad00[0x10];
    Buffer_140C0B450 tBuffer;   // 0x10
    char aPad28[0x38];
};

// A buffer and what follows it.
template <int N>
struct EntryB_140C0B450
{
    Buffer_140C0B450 tBuffer;   // 0x00
    char aPad18[N];
};

struct Object_140C0B450
{
    Optional_140C0B450<EntryA_140C0B450> tFirst;                 // 0x000
    Optional_140C0B450<EntryB_140C0B450<0x38> > tSecond;         // 0x068
    Optional_140C0B450<Inline_140C0B450<8> > tThird;             // 0x0C0
    Optional_140C0B450<EntryB_140C0B450<0x100> > tFourth;        // 0x0E8
    Optional_140C0B450<Inline_140C0B450<3> > tFifth;             // 0x208
};

// Destroys the object's members in reverse order.
// 0x0000000140C0B450
void sub_0000000140C0B450(Object_140C0B450* pThis)
{
    pThis->~Object_140C0B450();
}
