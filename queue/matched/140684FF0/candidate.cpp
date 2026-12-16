union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_140684FF0
{
    virtual void Destroy(unsigned int nFlags);
};

// The tagged slot's inline destructor: destroys the held object (inline or on the heap), then resets the slot.
inline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_140684FF0* pHeld = pTagged->bHeap ? (Held_140684FF0*)(pTagged->nValue & ~1ull) : (Held_140684FF0*)pTagged;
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
struct Repeated_140684FF0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10
};

// The repeated field's inline destructor.
inline void DestroyRepeated(Repeated_140684FF0* pRepeated)
{
    if (pRepeated->nCapacity >= 0)
    {
        void* pData = pRepeated->pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
}

struct Object_140684FF0
{
    char aPad00[0x10];
    Repeated_140684FF0 tRepeated10;   // 0x10
    char aPad28[0x10];
    Repeated_140684FF0 tRepeated38;   // 0x38
    char aPad50[0x10];
    Repeated_140684FF0 tRepeated60;   // 0x60
    char aPad78[0x18];
    Tagged14005F1C0 tTagged90;   // 0x90
    char aPad98[0x20];
    Tagged14005F1C0 tTaggedB8;   // 0xB8
    char aPadC0[0x20];
    Tagged14005F1C0 tTaggedE0;   // 0xE0
};

// Destroys the message's fields: the held object in each tagged slot and the storage of each repeated field.
// 0x0000000140684FF0
void sub_0000000140684FF0(Object_140684FF0* pThis)
{
    DestroyHeld(&pThis->tTaggedE0);
    DestroyHeld(&pThis->tTaggedB8);
    DestroyHeld(&pThis->tTagged90);
    DestroyRepeated(&pThis->tRepeated60);
    DestroyRepeated(&pThis->tRepeated38);
    DestroyRepeated(&pThis->tRepeated10);
}

