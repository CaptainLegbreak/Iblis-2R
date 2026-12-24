// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct Payload_14030D9F0
{
    char aData[0x2838];
};

struct Boxed_14030D9F0
{
    const void* pVtbl;               // 0x00
    Payload_14030D9F0 tPayload;      // 0x08
};

struct Holder_14030D9F0
{
    unsigned long long nTagged;      // 0x00: heap pointer | 1, or 1 while empty
};

extern void* g_0000000141645CB8[];   // 0x0000000141645CB8
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_14030D9F0(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// Boxes a copy of the payload on the heap: the holder is marked empty, the box is allocated (16-aligned), the holder
// takes its tagged pointer unless the box is the holder itself, and the payload is copied in behind the box's vtable.
// 0x000000014030D9F0
Holder_14030D9F0* sub_000000014030D9F0(Holder_14030D9F0* pThis, const Payload_14030D9F0* pSource, void* pUnused2, void* pUnused3)
{
    DroppedBuffer_14030D9F0(3);
    pThis->nTagged = 1;
    Boxed_14030D9F0* pBox = static_cast<Boxed_14030D9F0*>(sub_0000000140B3AC60()->Alloc(0x2840, 0x10));
    if (static_cast<void*>(pBox) != static_cast<void*>(pThis))
        pThis->nTagged = reinterpret_cast<unsigned long long>(pBox) | 1;
    pBox->tPayload = *pSource;
    pBox->pVtbl = g_0000000141645CB8;
    return pThis;
}
