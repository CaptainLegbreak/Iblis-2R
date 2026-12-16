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
struct Buffer_140C04870
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140C04870()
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
struct Optional_140C04870
{
    union
    {
        T tValue;
    };
    bool bHasValue;

    ~Optional_140C04870()
    {
        if (bHasValue)
            tValue.~T();
        bHasValue = false;
    }
};

// Inline bytes that need no destruction.
template <int N>
struct Inline_140C04870
{
    char aData[N];
};

// A buffer with inline bytes before and after it.
template <int nBefore, int nAfter>
struct Entry_140C04870
{
    char aBefore[nBefore];
    Buffer_140C04870 tBuffer;
    char aAfter[nAfter];
};

// A buffer with inline bytes after it.
template <int nAfter>
struct EntryTail_140C04870
{
    Buffer_140C04870 tBuffer;
    char aAfter[nAfter];
};

struct Object_140C04870
{
    char aPad00[0x10];
    Buffer_140C04870 tBuffer10;   // 0x10
    Optional_140C04870<Inline_140C04870<0x18> > tOptional28;   // 0x28
    char aPad41[0x7];
    Optional_140C04870<EntryTail_140C04870<0x10> > tOptional48;   // 0x48
    Optional_140C04870<Inline_140C04870<0x8> > tOptional78;   // 0x78
    char aPad81[0x7];
    Optional_140C04870<EntryTail_140C04870<0x10> > tOptional88;   // 0x88
    Buffer_140C04870 tBufferB8;   // 0xB8
};

// Destroys the object's members in reverse order.
// 0x0000000140C04870
void sub_0000000140C04870(Object_140C04870* pThis)
{
    pThis->~Object_140C04870();
}
