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
struct Buffer_140D32750
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140D32750()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// A buffer behind a flag byte (with a byte before the flag in the second one): destroying it frees the buffer, then
// clears the flag.
template <class Head>
struct Slot_140D32750
{
    Head tHead;
    union
    {
        Buffer_140D32750 tBuffer;
    };

    ~Slot_140D32750()
    {
        tBuffer.~Buffer_140D32750();
        tHead.bFlag = false;
    }
};

struct Flag_140D32750
{
    bool bFlag;
};

struct ByteFlag_140D32750
{
    char cByte;
    bool bFlag;
};

struct Object_140D32750
{
    char aPad00[0x10];
    Slot_140D32750<Flag_140D32750> tFirst;    // 0x10
    char aPad30[0x18];
    Slot_140D32750<ByteFlag_140D32750> tSecond;   // 0x48
};

// Destroys both flagged buffers, the later one first.
// 0x0000000140D32750
void sub_0000000140D32750(Object_140D32750* pThis)
{
    pThis->~Object_140D32750();
}
