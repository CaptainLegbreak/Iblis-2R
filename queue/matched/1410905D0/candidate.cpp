// Destructor body: destroys the object held in the small-buffer slot at +0x30 (inline, or on the heap when the slot's
// low bit is set) and releases the slot, then frees the buffer at +0x08 when it owns its memory.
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

struct Object_1410905D0
{
    void* p0;
    void* pData;                            // 0x08
    unsigned long long nCount;              // 0x10
    long long nCapacity;                    // 0x18
    char pad20[0x10];
    sub_0000000140064930_Slot tSlot;        // 0x30
};

// 0x00000001410905D0
void sub_00000001410905D0(Object_1410905D0* pObject)
{
    sub_0000000140064930_Object* pHeld = (*(unsigned char*)&pObject->tSlot & 1)
        ? (sub_0000000140064930_Object*)(pObject->tSlot.nTagged & ~1ull)
        : (sub_0000000140064930_Object*)&pObject->tSlot;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005EF70(&pObject->tSlot);
    }
    if (pObject->nCapacity >= 0)
    {
        void* pMemory = pObject->pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}
