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
struct Buffer_140CAF8F0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140CAF8F0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// A buffer behind a flag byte (with a byte before the flag in the second one): destroying it frees the buffer, then
// clears the flag.
template <class Head>
struct Slot_140CAF8F0
{
    Head tHead;
    union
    {
        Buffer_140CAF8F0 tBuffer;
    };

    ~Slot_140CAF8F0()
    {
        tBuffer.~Buffer_140CAF8F0();
        tHead.bFlag = false;
    }
};

struct Flag_140CAF8F0
{
    bool bFlag;
};

struct ByteFlag_140CAF8F0
{
    char cByte;
    bool bFlag;
};

struct Object_140CAF8F0
{
    char aPad00[0x10];
    Slot_140CAF8F0<Flag_140CAF8F0> tFirst;    // 0x10
    char aPad30[0x18];
    Slot_140CAF8F0<ByteFlag_140CAF8F0> tSecond;   // 0x48
};

// Destroys both flagged buffers, the later one first.
// 0x0000000140CAF8F0
void sub_0000000140CAF8F0(Object_140CAF8F0* pThis)
{
    pThis->~Object_140CAF8F0();
}
