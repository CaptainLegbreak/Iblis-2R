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
struct Buffer_1404E24F0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_1404E24F0()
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
struct Optional_1404E24F0
{
    union
    {
        T tValue;
    };
    bool bHasValue;

    ~Optional_1404E24F0()
    {
        if (bHasValue)
            tValue.~T();
        bHasValue = false;
    }
};

// Inline bytes that need no destruction.
template <int N>
struct Inline_1404E24F0
{
    char aData[N];
};

// A buffer with inline bytes before and after it.
template <int nBefore, int nAfter>
struct Entry_1404E24F0
{
    char aBefore[nBefore];
    Buffer_1404E24F0 tBuffer;
    char aAfter[nAfter];
};

// A buffer with inline bytes after it.
template <int nAfter>
struct EntryTail_1404E24F0
{
    Buffer_1404E24F0 tBuffer;
    char aAfter[nAfter];
};

struct Object_1404E24F0
{
    Buffer_1404E24F0 tBuffer00;   // 0x0
    char aPad18[0x408];
    Buffer_1404E24F0 tBuffer420;   // 0x420
    char aPad438[0x408];
    Buffer_1404E24F0 tBuffer840;   // 0x840
    char aPad858[0x408];
    Buffer_1404E24F0 tBufferC60;   // 0xC60
    char aPadC78[0x408];
    Buffer_1404E24F0 tBuffer1080;   // 0x1080
    char aPad1098[0x408];
    Buffer_1404E24F0 tBuffer14A0;   // 0x14A0
};

// Destroys the object's members in reverse order.
// 0x00000001404E24F0
void sub_00000001404E24F0(Object_1404E24F0* pThis)
{
    pThis->~Object_1404E24F0();
}
