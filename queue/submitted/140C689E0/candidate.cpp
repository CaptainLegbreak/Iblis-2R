union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_140C689E0
{
    virtual void Destroy(unsigned int nFlags);
};

// The tagged slot's inline destructor: destroys the held object (inline or on the heap), then resets the slot.
inline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_140C689E0* pHeld = pTagged->bHeap ? (Held_140C689E0*)(pTagged->nValue & ~1ull) : (Held_140C689E0*)pTagged;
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
struct Repeated_140C689E0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10
};

// The repeated field's inline destructor.
inline void DestroyRepeated(Repeated_140C689E0* pRepeated)
{
    if (pRepeated->nCapacity >= 0)
    {
        void* pData = pRepeated->pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
}

struct Object_140C689E0
{
    Repeated_140C689E0 tRepeated00;   // 0x0
    char aPad18[0x10];
    Repeated_140C689E0 tRepeated28;   // 0x28
    char aPad40[0x10];
    Repeated_140C689E0 tRepeated50;   // 0x50
    char aPad68[0x10];
    Tagged14005F1C0 tTagged78;   // 0x78
};

// Destroys the message's fields: the held object in each tagged slot and the storage of each repeated field.
// 0x0000000140C689E0
void sub_0000000140C689E0(Object_140C689E0* pThis)
{
    DestroyHeld(&pThis->tTagged78);
    DestroyRepeated(&pThis->tRepeated50);
    DestroyRepeated(&pThis->tRepeated28);
    DestroyRepeated(&pThis->tRepeated00);
}

