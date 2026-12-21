struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Held_140064BE0
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Release();
};

// A tagged small-buffer slot: the held object is inline, or on the heap when bit 0 is set.
struct Function_140066270
{
    Tagged14005F1C0 tTagged;      // 0x00

    ~Function_140066270()
    {
        Held_140064BE0* pHeld = tTagged.bHeap ? (Held_140064BE0*)(tTagged.nValue & ~1ull) : (Held_140064BE0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

struct String_140066270
{
    ~String_140066270()
    {
        if (nCapacity >= 0)
        {
            void* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }

    void* pData;            // 0x00
    long long nSize;        // 0x08
    long long nCapacity;    // 0x10
};

struct Object_140066270
{
    String_140066270 tName;         // 0x00
    char pad18[0xA8];               // 0x18
    Function_140066270 tCallback;   // 0xC0
};

// Destroys the callback, then frees the name's buffer.
// 0x0000000140066270
void sub_0000000140066270(Object_140066270* pThis)
{
    pThis->~Object_140066270();
}
