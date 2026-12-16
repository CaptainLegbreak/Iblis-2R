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
struct Buffer_141360D90
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_141360D90()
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
struct Optional_141360D90
{
    union
    {
        T tValue;
    };
    bool bHasValue;

    ~Optional_141360D90()
    {
        if (bHasValue)
            tValue.~T();
        bHasValue = false;
    }
};

// Inline bytes that need no destruction.
template <int N>
struct Inline_141360D90
{
    char aData[N];
};

// A buffer with inline bytes before and after it.
template <int nBefore, int nAfter>
struct Entry_141360D90
{
    char aBefore[nBefore];
    Buffer_141360D90 tBuffer;
    char aAfter[nAfter];
};

// A buffer with inline bytes after it.
template <int nAfter>
struct EntryTail_141360D90
{
    Buffer_141360D90 tBuffer;
    char aAfter[nAfter];
};

struct Object_141360D90
{
    char aPad00[0x30];
    Buffer_141360D90 tBuffer30;   // 0x30
    char aPad48[0x10];
    Buffer_141360D90 tBuffer58;   // 0x58
    char aPad70[0x10];
    Buffer_141360D90 tBuffer80;   // 0x80
    char aPad98[0x10];
    Buffer_141360D90 tBufferA8;   // 0xA8
    char aPadC0[0x10];
    Buffer_141360D90 tBufferD0;   // 0xD0
    char aPadE8[0x10];
    Buffer_141360D90 tBufferF8;   // 0xF8
};

// Destroys the object's members in reverse order.
// 0x0000000141360D90
void sub_0000000141360D90(Object_141360D90* pThis)
{
    pThis->~Object_141360D90();
}
