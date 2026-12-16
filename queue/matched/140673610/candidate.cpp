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
struct Buffer_140673610
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140673610()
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
struct Optional_140673610
{
    union
    {
        T tValue;
    };
    bool bHasValue;

    ~Optional_140673610()
    {
        if (bHasValue)
            tValue.~T();
        bHasValue = false;
    }
};

// Inline bytes that need no destruction.
template <int N>
struct Inline_140673610
{
    char aData[N];
};

// A buffer with inline bytes before and after it.
template <int nBefore, int nAfter>
struct Entry_140673610
{
    char aBefore[nBefore];
    Buffer_140673610 tBuffer;
    char aAfter[nAfter];
};

// A buffer with inline bytes after it.
template <int nAfter>
struct EntryTail_140673610
{
    Buffer_140673610 tBuffer;
    char aAfter[nAfter];
};

struct Object_140673610
{
    Buffer_140673610 tBuffer00;   // 0x0
    char aPad18[0x18];
    Buffer_140673610 tBuffer30;   // 0x30
    char aPad48[0x18];
    Buffer_140673610 tBuffer60;   // 0x60
    char aPad78[0x18];
    Buffer_140673610 tBuffer90;   // 0x90
    char aPadA8[0x18];
    Buffer_140673610 tBufferC0;   // 0xC0
    char aPadD8[0x18];
    Buffer_140673610 tBufferF0;   // 0xF0
};

// Destroys the object's members in reverse order.
// 0x0000000140673610
void sub_0000000140673610(Object_140673610* pThis)
{
    pThis->~Object_140673610();
}
