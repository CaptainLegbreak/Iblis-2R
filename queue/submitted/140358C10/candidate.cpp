// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct Payload_140358C10
{
    char aData[0x2838];
};

struct Boxed_140358C10
{
    const void* pVtbl;               // 0x00
    Payload_140358C10 tPayload;      // 0x08
};

struct Holder_140358C10
{
    unsigned long long nTagged;      // 0x00: heap pointer | 1, or 1 while empty
};

extern void* g_00000001417323E8[];   // 0x00000001417323E8
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_140358C10(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// Boxes a copy of the payload on the heap: the holder is marked empty, the box is allocated (16-aligned), the holder
// takes its tagged pointer unless the box is the holder itself, and the payload is copied in behind the box's vtable.
// 0x0000000140358C10
Holder_140358C10* sub_0000000140358C10(Holder_140358C10* pThis, const Payload_140358C10* pSource, void* pUnused2, void* pUnused3)
{
    DroppedBuffer_140358C10(3);
    pThis->nTagged = 1;
    Boxed_140358C10* pBox = static_cast<Boxed_140358C10*>(sub_0000000140BB4BD0()->Alloc(0x2840, 0x10));
    if (static_cast<void*>(pBox) != static_cast<void*>(pThis))
        pThis->nTagged = reinterpret_cast<unsigned long long>(pBox) | 1;
    pBox->tPayload = *pSource;
    pBox->pVtbl = g_00000001417323E8;
    return pThis;
}
