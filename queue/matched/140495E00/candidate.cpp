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
struct Buffer_140495E00
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140495E00()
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
struct Optional_140495E00
{
    union
    {
        T tValue;
    };
    bool bHasValue;

    ~Optional_140495E00()
    {
        if (bHasValue)
            tValue.~T();
        bHasValue = false;
    }
};

// Inline bytes that need no destruction.
template <int N>
struct Inline_140495E00
{
    char aData[N];
};

// A buffer with inline bytes before and after it.
template <int nBefore, int nAfter>
struct Entry_140495E00
{
    char aBefore[nBefore];
    Buffer_140495E00 tBuffer;
    char aAfter[nAfter];
};

// A buffer with inline bytes after it.
template <int nAfter>
struct EntryTail_140495E00
{
    Buffer_140495E00 tBuffer;
    char aAfter[nAfter];
};

struct Object_140495E00
{
    Buffer_140495E00 tBuffer00;   // 0x0
    char aPad18[0x20];
    Buffer_140495E00 tBuffer38;   // 0x38
    char aPad50[0x20];
    Buffer_140495E00 tBuffer70;   // 0x70
    char aPad88[0x20];
    Buffer_140495E00 tBufferA8;   // 0xA8
    char aPadC0[0x20];
    Buffer_140495E00 tBufferE0;   // 0xE0
    char aPadF8[0x20];
    Buffer_140495E00 tBuffer118;   // 0x118
};

// Destroys the object's members in reverse order.
// 0x0000000140495E00
void sub_0000000140495E00(Object_140495E00* pThis)
{
    pThis->~Object_140495E00();
}
