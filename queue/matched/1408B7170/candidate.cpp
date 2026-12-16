union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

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
struct Repeated_1408B7170
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10
};

// The repeated field's inline destructor.
inline void DestroyRepeated(Repeated_1408B7170* pRepeated)
{
    if (pRepeated->nCapacity >= 0)
    {
        void* pData = pRepeated->pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
}

struct Object_1408B7170
{
    Repeated_1408B7170 tRepeated00;   // 0x0
    char aPad18[0xA0];
    Repeated_1408B7170 tRepeatedB8;   // 0xB8
    char aPadD0[0xA0];
    Repeated_1408B7170 tRepeated170;   // 0x170
    char aPad188[0xA0];
    Repeated_1408B7170 tRepeated228;   // 0x228
};

// Destroys the message's fields: the held object in each tagged slot and the storage of each repeated field.
// 0x00000001408B7170
void sub_00000001408B7170(Object_1408B7170* pThis)
{
    DestroyRepeated(&pThis->tRepeated228);
    DestroyRepeated(&pThis->tRepeated170);
    DestroyRepeated(&pThis->tRepeatedB8);
    DestroyRepeated(&pThis->tRepeated00);
}

