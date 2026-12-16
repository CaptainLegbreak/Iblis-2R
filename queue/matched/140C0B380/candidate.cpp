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
struct Buffer_140C0B380
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140C0B380()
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
struct Optional_140C0B380
{
    union
    {
        T tValue;
    };
    bool bHasValue;

    ~Optional_140C0B380()
    {
        if (bHasValue)
            tValue.~T();
        bHasValue = false;
    }
};

// Inline bytes that need no destruction.
template <int N>
struct Inline_140C0B380
{
    char aData[N];
};

// A buffer with inline bytes before and after it.
template <int nBefore, int nAfter>
struct Entry_140C0B380
{
    char aBefore[nBefore];
    Buffer_140C0B380 tBuffer;
    char aAfter[nAfter];
};

// A buffer with inline bytes after it.
template <int nAfter>
struct EntryTail_140C0B380
{
    Buffer_140C0B380 tBuffer;
    char aAfter[nAfter];
};

struct Object_140C0B380
{
    Optional_140C0B380<Entry_140C0B380<0x8, 0x40> > tOptional00;   // 0x0
    Optional_140C0B380<EntryTail_140C0B380<0x40> > tOptional68;   // 0x68
    Optional_140C0B380<EntryTail_140C0B380<0x18> > tOptionalC8;   // 0xC8
    Optional_140C0B380<Inline_140C0B380<0x8> > tOptional100;   // 0x100
    Optional_140C0B380<Inline_140C0B380<0xF> > tOptional109;   // 0x109
    Optional_140C0B380<Inline_140C0B380<0x7> > tOptional119;   // 0x119
    Optional_140C0B380<Inline_140C0B380<0x7> > tOptional121;   // 0x121
    Optional_140C0B380<Inline_140C0B380<0x7> > tOptional129;   // 0x129
};

// Destroys the object's members in reverse order.
// 0x0000000140C0B380
void sub_0000000140C0B380(Object_140C0B380* pThis)
{
    pThis->~Object_140C0B380();
}
