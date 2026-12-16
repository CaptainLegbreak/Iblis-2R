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
struct Buffer_14008CD50
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_14008CD50()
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
struct Optional_14008CD50
{
    union
    {
        T tValue;
    };
    bool bHasValue;

    ~Optional_14008CD50()
    {
        if (bHasValue)
            tValue.~T();
        bHasValue = false;
    }
};

// A buffer and the inline storage that follows it.
struct Entry_14008CD50
{
    Buffer_14008CD50 tBuffer;   // 0x00
    char aInline[0x100];        // 0x18
};

struct Object_14008CD50
{
    Optional_14008CD50<Entry_14008CD50> tFirst;    // 0x000
    Optional_14008CD50<Entry_14008CD50> tSecond;   // 0x120
    Optional_14008CD50<Entry_14008CD50> tThird;    // 0x240
};

// Destroys the three optional entries in reverse order.
// 0x000000014008CD50
void sub_000000014008CD50(Object_14008CD50* pThis)
{
    pThis->~Object_14008CD50();
}
