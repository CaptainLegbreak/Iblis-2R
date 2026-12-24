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
struct Buffer_140495D10
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140495D10()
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
struct Optional_140495D10
{
    union
    {
        T tValue;
    };
    bool bHasValue;

    ~Optional_140495D10()
    {
        if (bHasValue)
            tValue.~T();
        bHasValue = false;
    }
};

// Inline bytes that need no destruction.
template <int N>
struct Inline_140495D10
{
    char aData[N];
};

// A buffer with inline bytes before and after it.
template <int nBefore, int nAfter>
struct Entry_140495D10
{
    char aBefore[nBefore];
    Buffer_140495D10 tBuffer;
    char aAfter[nAfter];
};

// A buffer with inline bytes after it.
template <int nAfter>
struct EntryTail_140495D10
{
    Buffer_140495D10 tBuffer;
    char aAfter[nAfter];
};

struct Object_140495D10
{
    Buffer_140495D10 tBuffer00;   // 0x0
    char aPad18[0x408];
    Buffer_140495D10 tBuffer420;   // 0x420
    char aPad438[0x408];
    Buffer_140495D10 tBuffer840;   // 0x840
    char aPad858[0x408];
    Buffer_140495D10 tBufferC60;   // 0xC60
    char aPadC78[0x408];
    Buffer_140495D10 tBuffer1080;   // 0x1080
    char aPad1098[0x408];
    Buffer_140495D10 tBuffer14A0;   // 0x14A0
};

// Destroys the object's members in reverse order.
// 0x0000000140495D10
void sub_0000000140495D10(Object_140495D10* pThis)
{
    pThis->~Object_140495D10();
}
