union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_140C31B00
{
    virtual void Destroy(unsigned int nFlags);
};

// The tagged slot's inline destructor: destroys the held object (inline or on the heap), then resets the slot.
inline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_140C31B00* pHeld = pTagged->bHeap ? (Held_140C31B00*)(pTagged->nValue & ~1ull) : (Held_140C31B00*)pTagged;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005F1C0(pTagged);
    }
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A repeated field's storage: freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Repeated_140C31B00
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10
};

// The repeated field's inline destructor.
inline void DestroyRepeated(Repeated_140C31B00* pRepeated)
{
    if (pRepeated->nCapacity >= 0)
    {
        void* pData = pRepeated->pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
}

struct Object_140C31B00
{
    Repeated_140C31B00 tRepeated00;   // 0x0
    char aPad18[0x40];
    Tagged14005F1C0 tTagged58;   // 0x58
    char aPad60[0x20];
    Tagged14005F1C0 tTagged80;   // 0x80
    char aPad88[0x20];
    Tagged14005F1C0 tTaggedA8;   // 0xA8
    char aPadB0[0x20];
    Tagged14005F1C0 tTaggedD0;   // 0xD0
};

// Destroys the message's fields: the held object in each tagged slot and the storage of each repeated field.
// 0x0000000140C31B00
void sub_0000000140C31B00(Object_140C31B00* pThis)
{
    DestroyHeld(&pThis->tTaggedD0);
    DestroyHeld(&pThis->tTaggedA8);
    DestroyHeld(&pThis->tTagged80);
    DestroyHeld(&pThis->tTagged58);
    DestroyRepeated(&pThis->tRepeated00);
}

