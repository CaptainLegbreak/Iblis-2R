union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_1407E4890
{
    virtual void Destroy(unsigned int nFlags);
};

// The tagged slot's inline destructor: destroys the held object (inline or on the heap), then resets the slot.
inline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_1407E4890* pHeld = pTagged->bHeap ? (Held_1407E4890*)(pTagged->nValue & ~1ull) : (Held_1407E4890*)pTagged;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005EF70(pTagged);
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A repeated field's storage: freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Repeated_1407E4890
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10
};

// The repeated field's inline release: frees the storage and forgets it.
inline void ReleaseRepeated(Repeated_1407E4890* pRepeated)
{
    if (pRepeated->nCapacity >= 0)
    {
        void* pData = pRepeated->pData;
        sub_0000000140B3AC60()->Free(pData);
        pRepeated->pData = nullptr;
    }
}

struct Object_0000000140930360
{
    char aPad00[0x30];
    Repeated_1407E4890 tRepeated30;   // 0x30
    Repeated_1407E4890 tRepeated48;   // 0x48
    char aPad60[0x20];
    Tagged14005F1C0 tTagged80;   // 0x80
};

// Destroys the message's fields: the held object in each tagged slot and the storage of each repeated field.
// 0x00000001407E4890
void sub_00000001407E4890(Object_0000000140930360* pThis)
{
    DestroyHeld(&pThis->tTagged80);
    ReleaseRepeated(&pThis->tRepeated48);
    ReleaseRepeated(&pThis->tRepeated30);
}

