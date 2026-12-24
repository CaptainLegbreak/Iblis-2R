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
struct Buffer_1412D6300
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_1412D6300()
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
struct Optional_1412D6300
{
    union
    {
        T tValue;
    };
    bool bHasValue;

    ~Optional_1412D6300()
    {
        if (bHasValue)
            tValue.~T();
        bHasValue = false;
    }
};

// Inline bytes that need no destruction.
template <int N>
struct Inline_1412D6300
{
    char aData[N];
};

// A buffer with inline bytes before and after it.
template <int nBefore, int nAfter>
struct Entry_1412D6300
{
    char aBefore[nBefore];
    Buffer_1412D6300 tBuffer;
    char aAfter[nAfter];
};

// A buffer with inline bytes after it.
template <int nAfter>
struct EntryTail_1412D6300
{
    Buffer_1412D6300 tBuffer;
    char aAfter[nAfter];
};

struct Object_1412D6300
{
    char aPad00[0x30];
    Buffer_1412D6300 tBuffer30;   // 0x30
    char aPad48[0x10];
    Buffer_1412D6300 tBuffer58;   // 0x58
    char aPad70[0x10];
    Buffer_1412D6300 tBuffer80;   // 0x80
    char aPad98[0x10];
    Buffer_1412D6300 tBufferA8;   // 0xA8
    char aPadC0[0x10];
    Buffer_1412D6300 tBufferD0;   // 0xD0
    char aPadE8[0x10];
    Buffer_1412D6300 tBufferF8;   // 0xF8
};

// Destroys the object's members in reverse order.
// 0x00000001412D6300
void sub_00000001412D6300(Object_1412D6300* pThis)
{
    pThis->~Object_1412D6300();
}
