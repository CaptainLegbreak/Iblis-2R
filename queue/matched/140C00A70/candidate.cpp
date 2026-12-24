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
struct Buffer_140C00A70
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140C00A70()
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
struct Optional_140C00A70
{
    union
    {
        T tValue;
    };
    bool bHasValue;

    ~Optional_140C00A70()
    {
        if (bHasValue)
            tValue.~T();
        bHasValue = false;
    }
};

// Inline bytes that need no destruction.
template <int N>
struct Inline_140C00A70
{
    char aData[N];
};

// A buffer with inline bytes before and after it.
template <int nBefore, int nAfter>
struct Entry_140C00A70
{
    char aBefore[nBefore];
    Buffer_140C00A70 tBuffer;
    char aAfter[nAfter];
};

// A buffer with inline bytes after it.
template <int nAfter>
struct EntryTail_140C00A70
{
    Buffer_140C00A70 tBuffer;
    char aAfter[nAfter];
};

struct Object_140C00A70
{
    char aPad00[0x8];
    Buffer_140C00A70 tBuffer08;   // 0x8
    char aPad20[0x100];
    Buffer_140C00A70 tBuffer120;   // 0x120
    char aPad138[0x20];
    Buffer_140C00A70 tBuffer158;   // 0x158
    char aPad170[0x100];
    Buffer_140C00A70 tBuffer270;   // 0x270
    char aPad288[0x100];
    Buffer_140C00A70 tBuffer388;   // 0x388
};

// Destroys the object's members in reverse order.
// 0x0000000140C00A70
void sub_0000000140C00A70(Object_140C00A70* pThis)
{
    pThis->~Object_140C00A70();
}
