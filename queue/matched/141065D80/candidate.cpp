// Destructor body: frees the buffer at +0x38 when it owns its memory, then destroys the object held in the small-buffer
// slot at +0x08 (inline, or on the heap when the slot's low bit is set) and releases the slot.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct sub_0000000140064930_Object
{
    virtual void Destroy(int nFlags);
};

struct sub_0000000140064930_Slot
{
    unsigned long long nTagged;             // 0x00
};

void sub_000000014005EF70(sub_0000000140064930_Slot* pSlot);   // 0x000000014005EF70

struct Object_141065D80
{
    void* p0;
    sub_0000000140064930_Slot tSlot;        // 0x08
    char pad10[0x28];
    void* pData;                            // 0x38
    unsigned long long nCount;              // 0x40
    long long nCapacity;                    // 0x48
};

// 0x0000000141065D80
void sub_0000000141065D80(Object_141065D80* pObject)
{
    if (pObject->nCapacity >= 0)
    {
        void* pMemory = pObject->pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
    sub_0000000140064930_Object* pHeld = (*(unsigned char*)&pObject->tSlot & 1)
        ? (sub_0000000140064930_Object*)(pObject->tSlot.nTagged & ~1ull)
        : (sub_0000000140064930_Object*)&pObject->tSlot;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005EF70(&pObject->tSlot);
    }
}
