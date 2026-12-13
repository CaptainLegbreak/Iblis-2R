// Destructor body: destroys the object held in the small-buffer slot at +0xC0 (inline, or on the heap when the slot's
// low bit is set) and releases the slot, then frees the buffer at +0x00 when it owns its memory.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct sub_0000000140069E80_Object
{
    virtual void Destroy(int nFlags);
};

struct sub_0000000140069E80_Slot
{
    unsigned long long nTagged;             // 0x00
};

void sub_000000014005F1C0(sub_0000000140069E80_Slot* pSlot);   // 0x000000014005F1C0

struct Object_140066270
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10
    char pad18[0x10];
    sub_0000000140069E80_Slot tSlot;        // 0xC0
};

// 0x0000000140066270
void sub_0000000140066270(Object_140066270* pObject)
{
    sub_0000000140069E80_Object* pHeld = (*(unsigned char*)&pObject->tSlot & 1)
        ? (sub_0000000140069E80_Object*)(pObject->tSlot.nTagged & ~1ull)
        : (sub_0000000140069E80_Object*)&pObject->tSlot;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005F1C0(&pObject->tSlot);
    }
    if (pObject->nCapacity >= 0)
    {
        void* pMemory = pObject->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}
