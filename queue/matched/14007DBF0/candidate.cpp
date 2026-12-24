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
struct Buffer_14007DBF0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_14007DBF0()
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
struct Optional_14007DBF0
{
    union
    {
        T tValue;
    };
    bool bHasValue;

    ~Optional_14007DBF0()
    {
        if (bHasValue)
            tValue.~T();
        bHasValue = false;
    }
};

// A buffer and the inline storage that follows it.
struct Entry_14007DBF0
{
    Buffer_14007DBF0 tBuffer;   // 0x00
    char aInline[0x100];        // 0x18
};

struct Object_14007DBF0
{
    Optional_14007DBF0<Entry_14007DBF0> tFirst;    // 0x000
    Optional_14007DBF0<Entry_14007DBF0> tSecond;   // 0x120
    Optional_14007DBF0<Entry_14007DBF0> tThird;    // 0x240
};

// Destroys the three optional entries in reverse order.
// 0x000000014007DBF0
void sub_000000014007DBF0(Object_14007DBF0* pThis)
{
    pThis->~Object_14007DBF0();
}
