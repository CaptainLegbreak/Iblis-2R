struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Held_14005FCE0
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Release();
};

// A tagged small-buffer slot: the held object is inline, or on the heap when bit 0 is set.
struct Function_140061370
{
    Tagged14005F1C0 tTagged;      // 0x00

    ~Function_140061370()
    {
        Held_14005FCE0* pHeld = tTagged.bHeap ? (Held_14005FCE0*)(tTagged.nValue & ~1ull) : (Held_14005FCE0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};

struct String_140061370
{
    ~String_140061370()
    {
        if (nCapacity >= 0)
        {
            void* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }

    void* pData;            // 0x00
    long long nSize;        // 0x08
    long long nCapacity;    // 0x10
};

struct Object_140061370
{
    String_140061370 tName;         // 0x00
    char pad18[0xA8];               // 0x18
    Function_140061370 tCallback;   // 0xC0
};

// Destroys the callback, then frees the name's buffer.
// 0x0000000140061370
void sub_0000000140061370(Object_140061370* pThis)
{
    pThis->~Object_140061370();
}
